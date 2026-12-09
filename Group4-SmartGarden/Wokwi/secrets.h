#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

#define THINGNAME "Group4_ESP32"

const char AWS_IOT_ENDPOINT[] =
"a3jwmvnik235rs-ats.iot.us-east-1.amazonaws.com";

static const char AWS_CERT_CA[] = R"EOF(
-----BEGIN CERTIFICATE-----

-----END CERTIFICATE-----
)EOF";

static const char AWS_CERT_CRT[] = R"KEY(
-----BEGIN CERTIFICATE-----

-----END CERTIFICATE-----

)KEY";

static const char AWS_CERT_PRIVATE[] = R"KEY(
-----BEGIN RSA PRIVATE KEY-----

-----END RSA PRIVATE KEY-----

)KEY";