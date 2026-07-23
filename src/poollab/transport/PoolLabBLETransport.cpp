#include "poollab/transport/PoolLabBLETransport.h"

#include <BLEAdvertisedDevice.h>
#include <BLEClient.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <BLERemoteCharacteristic.h>
#include <BLERemoteDescriptor.h>
#include <BLERemoteService.h>

#include <algorithm>
#include <string>
#include <string.h>

namespace
{

constexpr const char *kPoolLabServiceUuid =
    "593FAE78-D97C-438D-92E4-FC082B5EC218";

constexpr const char *kMosiCommandUuid =
    "79989C85-B98E-4A73-A3AA-BA95E55E5EED";

constexpr const char *kMisoCommandUuid =
    "0304B80F-FF49-4D59-9B7A-6C53F716C959";

constexpr const char *kMisoSignalUuid =
    "4E1765D2-8517-4A6A-A8A1-39D8FCBBD40C";

constexpr uint16_t kClientCharacteristicConfigDescriptor = 0x2902;

#if defined(POOLLAB_DEBUG)
void debugPrint(const String &message)
{
    Serial.println(message);
}
#else
void debugPrint(const String &message)
{
    (void)message;
}
#endif

} // namespace

namespace poollab
{

static PoolLabBLETransport *gScanOwner = nullptr;
static PoolLabBLETransport *gNotificationOwner = nullptr;

class PoolLabBLEAdvertisedDeviceCallback : public BLEAdvertisedDeviceCallbacks
{
public:
    void onResult(BLEAdvertisedDevice device) override
    {
        if (gScanOwner == nullptr)
        {
            return;
        }

        if (!device.haveName())
        {
            return;
        }

        const String name(device.getName().c_str());
        const String address(device.getAddress().toString().c_str());

        gScanOwner->handleAdvertisement(
            name,
            address,
            device.getRSSI()
        );
    }
};

void poolLabMisoSignalCallback(
    BLERemoteCharacteristic *characteristic,
    uint8_t *data,
    size_t length,
    bool isNotify
)
{
    (void)characteristic;
    (void)isNotify;

    if (gNotificationOwner == nullptr)
    {
        return;
    }

    gNotificationOwner->handleNotification(data, length);
}

PoolLabBLETransport::PoolLabBLETransport() = default;

PoolLabBLETransport::PoolLabBLETransport(
    const PoolLabBLETransportConfig &config
) :
    config_(config)
{
}

PoolLabBLETransport::~PoolLabBLETransport()
{
    end();
}

void PoolLabBLETransport::setConfig(const PoolLabBLETransportConfig &config)
{
    config_ = config;
}

const PoolLabBLETransportConfig &PoolLabBLETransport::getConfig() const
{
    return config_;
}

PoolLabError PoolLabBLETransport::begin()
{
    if (initialized_)
    {
        return PoolLabError::Ok;
    }

    BLEDevice::init("");

    scanner_ = BLEDevice::getScan();
    if (scanner_ == nullptr)
    {
        return PoolLabError::BLEError;
    }

    scanner_->setAdvertisedDeviceCallbacks(
        new PoolLabBLEAdvertisedDeviceCallback()
    );
    scanner_->setActiveScan(true);

    gScanOwner = this;
    gNotificationOwner = this;

    initialized_ = true;
    return PoolLabError::Ok;
}

void PoolLabBLETransport::end()
{
    disconnect();
    resetDiscoveryState();
    initialized_ = false;

    if (scanner_ != nullptr)
    {
        scanner_->stop();
        scanner_->clearResults();
        scanner_ = nullptr;
    }

    if (gScanOwner == this)
    {
        gScanOwner = nullptr;
    }

    if (gNotificationOwner == this)
    {
        gNotificationOwner = nullptr;
    }
}

PoolLabError PoolLabBLETransport::scanForDevice()
{
    if (!initialized_)
    {
        const PoolLabError error = begin();
        if (error != PoolLabError::Ok)
        {
            return error;
        }
    }

    if (scanner_ == nullptr)
    {
        return PoolLabError::BLEError;
    }

    resetDiscoveryState();
    scanner_->clearResults();
    gScanOwner = this;

    const uint32_t scanDurationSeconds = std::max<uint32_t>(
        1,
        (config_.scanDurationMs + 999U) / 1000U
    );

    debugPrint("[PoolLabBLETransport] Scanning for PoolLab device...");

    scanner_->start(scanDurationSeconds, false);
    scanner_->stop();

    if (!discoveredDevice_.valid)
    {
        scanner_->clearResults();
        return PoolLabError::Timeout;
    }

    scanner_->clearResults();
    return PoolLabError::Ok;
}

bool PoolLabBLETransport::hasDiscoveredDevice() const
{
    return discoveredDevice_.valid;
}

const PoolLabDiscoveredDevice &PoolLabBLETransport::getLastDiscoveredDevice() const
{
    return discoveredDevice_;
}

PoolLabError PoolLabBLETransport::connect()
{
    if (!initialized_)
    {
        const PoolLabError error = begin();
        if (error != PoolLabError::Ok)
        {
            return error;
        }
    }

    if (!discoveredDevice_.valid)
    {
        return PoolLabError::BLEError;
    }

    if (isConnected())
    {
        return PoolLabError::Ok;
    }

    disconnect();

    client_ = BLEDevice::createClient();
    if (client_ == nullptr)
    {
        return PoolLabError::BLEError;
    }

    debugPrint("[PoolLabBLETransport] Connecting...");

    const uint32_t startMs = millis();
    BLEAddress address(discoveredDevice_.address.c_str());
    const bool connectResult = client_->connect(address);
    const uint32_t elapsedMs = millis() - startMs;

    if (!connectResult)
    {
        disconnect();
        return (elapsedMs > config_.connectTimeoutMs)
            ? PoolLabError::Timeout
            : PoolLabError::BLEError;
    }

    if (elapsedMs > config_.connectTimeoutMs)
    {
        disconnect();
        return PoolLabError::Timeout;
    }

    if (!client_->isConnected())
    {
        disconnect();
        return PoolLabError::BLEError;
    }

    connected_ = true;

    const PoolLabError resolveError = resolveCharacteristics();
    if (resolveError != PoolLabError::Ok)
    {
        disconnect();
        return resolveError;
    }

    gNotificationOwner = this;

    const PoolLabError notifyError = enableNotifications();
    if (notifyError != PoolLabError::Ok)
    {
        disconnect();
        return notifyError;
    }

    debugPrint("[PoolLabBLETransport] Connected and notifications enabled.");

    return PoolLabError::Ok;
}

void PoolLabBLETransport::disconnect()
{
    clearNotification();
    disableNotifications();

    if (client_ != nullptr)
    {
        if (client_->isConnected())
        {
            client_->disconnect();
        }

        delete client_;
        client_ = nullptr;
    }

    resetConnectionState();
}

bool PoolLabBLETransport::isConnected() const
{
    if (!connected_ || client_ == nullptr)
    {
        return false;
    }

    return client_->isConnected();
}

PoolLabError PoolLabBLETransport::writeCommandCharacteristic(
    const uint8_t *data,
    size_t length,
    bool withResponse
)
{
    if (!isConnected() || mosiCommand_ == nullptr)
    {
        return PoolLabError::NotConnected;
    }

    if (data == nullptr || length == 0)
    {
        return PoolLabError::ProtocolError;
    }

    mosiCommand_->writeValue(
        const_cast<uint8_t *>(data),
        length,
        withResponse
    );

    if (!client_->isConnected())
    {
        return PoolLabError::BLEError;
    }

    return PoolLabError::Ok;
}

PoolLabError PoolLabBLETransport::readResponseCharacteristic(
    uint8_t *buffer,
    size_t capacity,
    size_t &bytesRead
)
{
    bytesRead = 0;

    if (!isConnected() || misoCommand_ == nullptr)
    {
        return PoolLabError::NotConnected;
    }

    if (buffer == nullptr || capacity == 0)
    {
        return PoolLabError::ProtocolError;
    }

    const std::string value = misoCommand_->readValue();

    if (!client_->isConnected())
    {
        return PoolLabError::BLEError;
    }

    if (value.size() > capacity)
    {
        return PoolLabError::InvalidLength;
    }

    if (!value.empty())
    {
        memcpy(buffer, value.data(), value.size());
    }

    bytesRead = value.size();
    return PoolLabError::Ok;
}

bool PoolLabBLETransport::hasNotification() const
{
    portENTER_CRITICAL(&notificationMux_);
    const bool pending = notificationPending_;
    portEXIT_CRITICAL(&notificationMux_);

    return pending;
}

void PoolLabBLETransport::clearNotification()
{
    portENTER_CRITICAL(&notificationMux_);
    notification_.clear();
    notificationPending_ = false;
    portEXIT_CRITICAL(&notificationMux_);
}

PoolLabError PoolLabBLETransport::waitForNotification(
    PoolLabNotificationFrame &outFrame,
    uint32_t timeoutMs
)
{
    outFrame.clear();

    const uint32_t effectiveTimeoutMs =
        (timeoutMs == 0)
            ? config_.notificationTimeoutMs
            : timeoutMs;

    const uint32_t startMs = millis();

    while (true)
    {
        portENTER_CRITICAL(&notificationMux_);
        const bool pending = notificationPending_;

        if (pending)
        {
            outFrame = notification_;
            notification_.clear();
            notificationPending_ = false;
            portEXIT_CRITICAL(&notificationMux_);

            return outFrame.valid
                ? PoolLabError::Ok
                : PoolLabError::InvalidResponse;
        }

        portEXIT_CRITICAL(&notificationMux_);

        if (!isConnected())
        {
            return PoolLabError::NotConnected;
        }

        if ((millis() - startMs) >= effectiveTimeoutMs)
        {
            return PoolLabError::Timeout;
        }

        delay(5);
    }
}

void PoolLabBLETransport::handleAdvertisement(
    const String &deviceName,
    const String &address,
    int rssi
)
{
    if (!matchesTargetDevice(deviceName))
    {
        return;
    }

    discoveredDevice_.name = deviceName;
    discoveredDevice_.address = address;
    discoveredDevice_.rssi = rssi;
    discoveredDevice_.valid = true;

    debugPrint(
        String("[PoolLabBLETransport] Found target device: ") +
        deviceName +
        " @ " +
        address
    );

    if (scanner_ != nullptr)
    {
        scanner_->stop();
    }
}

void PoolLabBLETransport::handleNotification(
    const uint8_t *data,
    size_t length
)
{
    if (data == nullptr || length == 0)
    {
        return;
    }

    if (length > PoolLabNotificationFrame::kMaxLength)
    {
        return;
    }

    portENTER_CRITICAL(&notificationMux_);

    notification_.clear();
    memcpy(notification_.data, data, length);
    notification_.length = length;
    notification_.receivedAtMs = millis();
    notification_.valid = true;
    notificationPending_ = true;

    portEXIT_CRITICAL(&notificationMux_);
}

void PoolLabBLETransport::resetDiscoveryState()
{
    discoveredDevice_.clear();
}

void PoolLabBLETransport::resetConnectionState()
{
    service_ = nullptr;
    mosiCommand_ = nullptr;
    misoCommand_ = nullptr;
    misoSignal_ = nullptr;
    connected_ = false;
    notificationsEnabled_ = false;
}

PoolLabError PoolLabBLETransport::resolveCharacteristics()
{
    if (!isConnected() || client_ == nullptr)
    {
        return PoolLabError::NotConnected;
    }

    service_ = client_->getService(BLEUUID(kPoolLabServiceUuid));
    if (service_ == nullptr)
    {
        return PoolLabError::BLEError;
    }

    mosiCommand_ = service_->getCharacteristic(BLEUUID(kMosiCommandUuid));
    misoCommand_ = service_->getCharacteristic(BLEUUID(kMisoCommandUuid));
    misoSignal_ = service_->getCharacteristic(BLEUUID(kMisoSignalUuid));

    if (mosiCommand_ == nullptr || misoCommand_ == nullptr || misoSignal_ == nullptr)
    {
        return PoolLabError::BLEError;
    }

    return PoolLabError::Ok;
}

PoolLabError PoolLabBLETransport::enableNotifications()
{
    if (!isConnected() || misoSignal_ == nullptr)
    {
        return PoolLabError::NotConnected;
    }

    BLERemoteDescriptor *descriptor = misoSignal_->getDescriptor(
        BLEUUID(kClientCharacteristicConfigDescriptor)
    );

    if (descriptor == nullptr)
    {
        return PoolLabError::BLEError;
    }

    gNotificationOwner = this;
    misoSignal_->registerForNotify(poolLabMisoSignalCallback);

    uint8_t enableNotification[2] = {0x01, 0x00};
    descriptor->writeValue(enableNotification, sizeof(enableNotification));

    delay(config_.postNotificationEnableDelayMs);
    clearNotification();

    notificationsEnabled_ = true;
    return PoolLabError::Ok;
}

void PoolLabBLETransport::disableNotifications()
{
    if (!notificationsEnabled_ || misoSignal_ == nullptr)
    {
        notificationsEnabled_ = false;
        return;
    }

    BLERemoteDescriptor *descriptor = misoSignal_->getDescriptor(
        BLEUUID(kClientCharacteristicConfigDescriptor)
    );

    if (descriptor != nullptr)
    {
        uint8_t disableNotification[2] = {0x00, 0x00};
        descriptor->writeValue(disableNotification, sizeof(disableNotification));
    }

    notificationsEnabled_ = false;
}

bool PoolLabBLETransport::matchesTargetDevice(const String &name) const
{
    return name == config_.targetDeviceName;
}

} // namespace poollab
