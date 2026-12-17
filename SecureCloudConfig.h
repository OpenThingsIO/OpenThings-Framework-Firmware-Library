#pragma once

#if defined(OTF_ESP32_WSS) && (!defined(ARDUINO) || !defined(ESP32))
#error "OTF_ESP32_WSS requires Arduino ESP32 with application-provided trust anchors"
#endif

// This opt-in is coupled to OpenGarage's reviewed ESP8266 transport, not a
// generic promise that upstream WebSockets verifies certificates on all targets.
#if defined(OTF_SECURE_CLOUD) && (!defined(ARDUINO) || !defined(ESP8266))
#error "OTF_SECURE_CLOUD requires the reviewed Arduino ESP8266 integration"
#endif
