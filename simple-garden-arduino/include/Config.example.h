#ifndef CONFIG_EXAMPLE_H
#define CONFIG_EXAMPLE_H

struct WifiNetwork {
  const char* ssid;
  const char* password;
};

static const WifiNetwork WIFI_NETWORKS[] = {
  {"HOME_SSID", "HOME_PASSWORD"},
  {"PHONE_HOTSPOT", "HOTSPOT_PASSWORD"},
};

static const size_t WIFI_NETWORKS_COUNT =
    sizeof(WIFI_NETWORKS) / sizeof(WIFI_NETWORKS[0]);

#endif