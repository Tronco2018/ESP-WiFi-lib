# WebLib — Simple ESP32 WiFi AP + WebServer

Lightweight helper library for running an Access Point (AP) and a minimal WebServer on an ESP32.

Files included
- `WebLib.h` — public declarations (classes and methods).
- `WebLib.cpp` — implementation (AP and Webserver classes).
- `casetta.ino` — example sketch (if present in your project root).

Overview
--------
This library exposes a tiny, easy-to-use API inside the `wbl` namespace:

- `wbl::AP` — create and start a WiFi Access Point (softAP).
- `wbl::Webserver` — a thin wrapper around `WebServer` to serve a single root HTML page and handle 404s.

API
---
Namespace: `wbl`

Class: `AP`
- Constructor: `AP(const char* ssid, const char* password)`
  - Creates an AP object configured with `ssid` and `password`.
- `const char* getSSID()`
  - Returns the configured SSID.
- `IPAddress getIP()`
  - Returns the soft AP IP (calls `WiFi.softAPIP()`).
- `bool startAP()`
  - Starts the AP. Returns `true` on success (calls `WiFi.softAP(ssid, password)`).

Class: `Webserver`
- Constructor: `Webserver(short port, const char* rootHtml)`
  - `port` is the listening TCP port (commonly `80`).
  - `rootHtml` is the HTML served at `/`.
- `void begin()`
  - Starts the underlying `WebServer`.
- `void handleClient()`
  - Call regularly from `loop()` to process client requests.

Notes: `handleRoot()` and `handleNotFound()` are implemented as internal handlers bound in the constructor.

Quick example (Arduino sketch)
------------------------------

```cpp
#include "WebLib.h"

// Create an AP named "MyAP" with password "pass1234"
wbl::AP ap("MyAP", "pass1234"); // passLength >= 8 characters

// Simple HTML page served at /
const char* rootHtml = "<html><head><title>WebLib</title></head>"
                       "<body><h1>Hello from WebLib</h1></body></html>";

// Web server on port 80
wbl::Webserver web(80, rootHtml);

void setup() {
  Serial.begin(115200);

  // Start the soft AP
  bool ok = ap.startAP();
  if (!ok) {
    Serial.println("Failed to start AP");
  } else {
    Serial.print("AP started. SSID: ");
    Serial.println(ap.getSSID());
    Serial.print("AP IP: ");
    Serial.println(ap.getIP());
  }

  // Start the webserver
  web.begin();
  Serial.println("Webserver started on port 80");
}

void loop() {
  // Must be called frequently to handle incoming HTTP requests
  web.handleClient();
}
```

How it works
------------
- The `AP` class wraps `WiFi.softAP(...)` and exposes helpers to get the configured SSID and the softAP IP.
- The `Webserver` class wraps an instance of the Arduino `WebServer` class. It registers two handlers on construction:
  - `/` → serves the provided root HTML with a `200` response and `text/html` content-type.
  - Not found → returns `404` with plain text.

Target platform
---------------
- Designed for ESP32 (uses `WiFi.h` and `WebServer.h`). The implementation in `WebLib.cpp` calls `WiFi.mode(WIFI_AP)` and `WiFi.softAP(...)`.

Troubleshooting
---------------
- If `startAP()` returns false:
  - Check that the SSID/password meet length and character restrictions. Try a shorter password to test.
  - Make sure ESP32 SDK is installed and board selected correctly in the Arduino IDE / PlatformIO.
- If the browser can't reach the device:
  - Connect your computer/phone to the AP SSID printed by `Serial`.
  - Check the IP printed by `ap.getIP()`; try opening that IP in a browser (e.g. `http://192.168.4.1`).
- If pages don't load or hang:
  - Ensure `web.handleClient()` is called frequently (from `loop()` with no long blocking delays).

Examples & next steps
---------------------
- Add routes: The current wrapper only serves a static root page and a 404. To add more endpoints, modify `WebLib.cpp` and register additional `server.on(...)` handlers.
- HTTPS: This library uses plain HTTP. For secure connections, consider alternatives that support TLS or run behind a reverse proxy.

License
-------
MIT — Feel free to reuse and adapt. Include attribution if you redistribute.

