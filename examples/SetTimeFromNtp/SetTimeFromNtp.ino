//
// Add these lines to your PlatFormIO
// board_build.partitions = huge_app.csv
// lib_deps = tzapu/WiFiManager
// 

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <time.h>

#include "PoolLab.h"
#include "poollab/util/TimeUtils.h"

using namespace poollab;

namespace
{

PoolLab pool;

// WiFiManager captive portal name
constexpr const char *kConfigPortalName = "PoolLab-TimeSetup";

// NTP servers
constexpr const char *kNtpServer1 = "pool.ntp.org";
constexpr const char *kNtpServer2 = "time.nist.gov";
constexpr const char *kNtpServer3 = "time.google.com";

// PoolLab timezone string
// This is optional, but useful if you want the PoolLab UI/menu time to match local time rules.
constexpr const char *kPoolLabTimezone = "Europe/Amsterdam";

bool connectWifi()
{
    WiFi.mode(WIFI_STA);

    WiFiManager wm;
    wm.setConfigPortalTimeout(180);

    Serial.println("Starting WiFiManager...");
    const bool connected = wm.autoConnect(kConfigPortalName);

    if (!connected)
    {
        Serial.println("WiFiManager failed or timed out.");
        return false;
    }

    Serial.println("WiFi connected.");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());

    return true;
}

bool syncTimeFromNtp(time_t &outEpoch)
{
    outEpoch = 0;

    // Request UTC time from NTP.
    // We set UTC here because PoolLab::setEpochTime() expects epoch seconds.
    configTime(0, 0, kNtpServer1, kNtpServer2, kNtpServer3);

    Serial.println("Waiting for NTP time sync...");

    constexpr uint32_t kTimeoutMs = 30000;
    const uint32_t startMs = millis();

    while ((millis() - startMs) < kTimeoutMs)
    {
        time_t now = time(nullptr);

        // Sanity check: any timestamp after 2023-01-01 is good enough
        if (now > 1672531200)
        {
            outEpoch = now;
            return true;
        }

        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("NTP sync timed out.");
    return false;
}

void printPoolLabTime()
{
    PoolLabQuickInfo info;
    PoolLabError error = pool.getQuickInfo(info);

    Serial.print("getQuickInfo() -> ");
    Serial.println(toString(error));

    if (error == PoolLabError::Ok)
    {
        Serial.print("PoolLab Device Time (UTC): ");
        Serial.println(util::TimeUtils::formatEpochUtc(info.timestamp));
    }
}

} // namespace

void setup()
{
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("=== PoolLab SetTimeFromNtp Example ===");

    if (!connectWifi())
    {
        return;
    }

    time_t ntpEpoch = 0;
    if (!syncTimeFromNtp(ntpEpoch))
    {
        return;
    }

    Serial.println();
    Serial.print("NTP Epoch: ");
    Serial.println(static_cast<uint64_t>(ntpEpoch));
    Serial.print("NTP UTC  : ");
    Serial.println(util::TimeUtils::formatEpochUtc(static_cast<uint64_t>(ntpEpoch)));

    PoolLabError error = pool.begin();
    if (error != PoolLabError::Ok)
    {
        Serial.print("begin() -> ");
        Serial.println(toString(error));
        return;
    }

    error = pool.scan();
    if (error != PoolLabError::Ok)
    {
        Serial.print("scan() -> ");
        Serial.println(toString(error));
        return;
    }

    error = pool.connect();
    if (error != PoolLabError::Ok)
    {
        Serial.print("connect() -> ");
        Serial.println(toString(error));
        return;
    }

    Serial.println();
    Serial.println("Current PoolLab time before update:");
    printPoolLabTime();

    error = pool.setEpochTime(static_cast<uint64_t>(ntpEpoch));
    Serial.print("setEpochTime() -> ");
    Serial.println(toString(error));

    if (error == PoolLabError::Ok)
    {
        error = pool.setTimezone(kPoolLabTimezone);
        Serial.print("setTimezone() -> ");
        Serial.println(toString(error));
    }

    if (error == PoolLabError::Ok)
    {
        Serial.println();
        Serial.println("PoolLab time after update:");
        printPoolLabTime();
    }

    pool.disconnect();
}

void loop()
{
    delay(1000);
}
