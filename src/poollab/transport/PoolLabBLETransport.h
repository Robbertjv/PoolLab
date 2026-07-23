#pragma once

#include <Arduino.h>

#include "poollab/PoolLabError.h"
#include "poollab/transport/PoolLabBLETransportTypes.h"

class BLEScan;
class BLEClient;
class BLERemoteService;
class BLERemoteCharacteristic;

namespace poollab
{

class PoolLabBLEAdvertisedDeviceCallback;

void poolLabMisoSignalCallback(
    BLERemoteCharacteristic *characteristic,
    uint8_t *data,
    size_t length,
    bool isNotify
);

class PoolLabBLETransport
{
public:
    PoolLabBLETransport();
    explicit PoolLabBLETransport(const PoolLabBLETransportConfig &config);
    ~PoolLabBLETransport();

    void setConfig(const PoolLabBLETransportConfig &config);
    const PoolLabBLETransportConfig &getConfig() const;

    PoolLabError begin();
    void end();

    PoolLabError scanForDevice();
    bool hasDiscoveredDevice() const;
    const PoolLabDiscoveredDevice &getLastDiscoveredDevice() const;

    PoolLabError connect();
    void disconnect();
    bool isConnected() const;

    PoolLabError writeCommandCharacteristic(
        const uint8_t *data,
        size_t length,
        bool withResponse = false
    );

    PoolLabError readResponseCharacteristic(
        uint8_t *buffer,
        size_t capacity,
        size_t &bytesRead
    );

    bool hasNotification() const;
    void clearNotification();

    PoolLabError waitForNotification(
        PoolLabNotificationFrame &outFrame,
        uint32_t timeoutMs = 0
    );

    void handleAdvertisement(
        const String &deviceName,
        const String &address,
        int rssi
    );

    void handleNotification(
        const uint8_t *data,
        size_t length
    );

private:
    void resetDiscoveryState();
    void resetConnectionState();
    PoolLabError resolveCharacteristics();
    PoolLabError enableNotifications();
    void disableNotifications();
    bool matchesTargetDevice(const String &name) const;

private:
    PoolLabBLETransportConfig config_;

    BLEScan *scanner_ = nullptr;
    BLEClient *client_ = nullptr;
    BLERemoteService *service_ = nullptr;
    BLERemoteCharacteristic *mosiCommand_ = nullptr;
    BLERemoteCharacteristic *misoCommand_ = nullptr;
    BLERemoteCharacteristic *misoSignal_ = nullptr;

    bool initialized_ = false;
    bool connected_ = false;
    bool notificationsEnabled_ = false;

    PoolLabDiscoveredDevice discoveredDevice_;

    mutable portMUX_TYPE notificationMux_ = portMUX_INITIALIZER_UNLOCKED;
    bool notificationPending_ = false;
    PoolLabNotificationFrame notification_;

    friend class PoolLabBLEAdvertisedDeviceCallback;
    friend void poolLabMisoSignalCallback(
        BLERemoteCharacteristic *characteristic,
        uint8_t *data,
        size_t length,
        bool isNotify
    );
};

} // namespace poollab
