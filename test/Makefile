CXX ?= g++
CXXFLAGS ?= -std=c++14 -Wall -Wextra -Werror -I..
SANITIZER_FLAGS ?= -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: test clean

.PHONY: test-reconnect-loopback
test-reconnect-loopback: test_reconnect_loopback
	python3 test_reconnect_loopback.py ./test_reconnect_loopback

test_reconnect_loopback: test_reconnect_loopback.cpp ../Websocket.cpp ../Websocket.h ../ReconnectPolicy.h
	$(CXX) -std=c++14 -O2 -include cstdint -include string.h -I.. \
		-I../../TinyWebsockets/tiny_websockets_lib/include \
		test_reconnect_loopback.cpp ../Websocket.cpp \
		../../TinyWebsockets/tiny_websockets_lib/src/*.cpp -lssl -lcrypto -o $@

test: test_cloud_pause_arduino test_websocket_pause_esp8266 test_http_parser test_etherport test_forwarded_request test_request test_string_builder test_cloud_dispatch_arduino test_cloud_dispatch_linux test_local_headers_arduino test_local_headers_linux test_websocket_reconnect test_websocket_reconnect_esp32
	python3 test_secure_cloud_config.py
	ASAN_OPTIONS=detect_leaks=1 ./test_cloud_pause_arduino
	ASAN_OPTIONS=detect_leaks=1 ./test_websocket_pause_esp8266
	./test_http_parser
	ASAN_OPTIONS=detect_leaks=0 ./test_etherport
	ASAN_OPTIONS=detect_leaks=0 ./test_forwarded_request
	ASAN_OPTIONS=detect_leaks=0 ./test_request
	ASAN_OPTIONS=detect_leaks=0:allocator_may_return_null=1 ./test_string_builder
	ASAN_OPTIONS=detect_leaks=1 ./test_cloud_dispatch_arduino
	ASAN_OPTIONS=detect_leaks=1 ./test_cloud_dispatch_linux
	ASAN_OPTIONS=detect_leaks=1 ./test_local_headers_arduino
	ASAN_OPTIONS=detect_leaks=1 ./test_local_headers_linux
	ASAN_OPTIONS=detect_leaks=1 ./test_websocket_reconnect
	ASAN_OPTIONS=detect_leaks=1 ./test_websocket_reconnect_esp32
	ASAN_OPTIONS=detect_leaks=1 ./test_websocket_wss_esp32
	ASAN_OPTIONS=detect_leaks=1 UBSAN_OPTIONS=halt_on_error=1 ./test_wss_adoption

test: test_websocket_wss_esp32 test_wss_adoption

test_wss_adoption: test_wss_adoption.cpp fakes/reconnect/WebSocketsClient.h fakes/Arduino.h ../Websocket.cpp ../Websocket.h ../ReconnectPolicy.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) -Ifakes/reconnect -Ifakes -DARDUINO=10800 -DESP32 -DOTF_ESP32_WSS \
		test_wss_adoption.cpp ../Websocket.cpp -o $@

test_websocket_reconnect: test_websocket_reconnect.cpp fakes/reconnect/WebSocketsClient.h fakes/Arduino.h ../Websocket.cpp ../Websocket.h ../ReconnectPolicy.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) -Ifakes/reconnect -Ifakes -DARDUINO=10800 -DESP8266 \
		test_websocket_reconnect.cpp ../Websocket.cpp -o $@

test_websocket_reconnect_esp32: test_websocket_reconnect.cpp fakes/reconnect/WebSocketsClient.h fakes/Arduino.h ../Websocket.cpp ../Websocket.h ../ReconnectPolicy.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) -Ifakes/reconnect -Ifakes -DARDUINO=10800 -DESP32 \
		test_websocket_reconnect.cpp ../Websocket.cpp -o $@

test_websocket_wss_esp32: test_websocket_reconnect.cpp fakes/reconnect/WebSocketsClient.h fakes/Arduino.h ../Websocket.cpp ../Websocket.h ../ReconnectPolicy.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) -Ifakes/reconnect -Ifakes -DARDUINO=10800 -DESP32 -DOTF_ESP32_WSS \
		test_websocket_reconnect.cpp ../Websocket.cpp -o $@

CLOUD_SOURCES = test_cloud_dispatch.cpp ../OpenThingsFramework.cpp ../ForwardedRequest.cpp \
	../Request.cpp ../Response.cpp ../StringBuilder.cpp ../HttpParser.cpp
CLOUD_HEADERS = fakes/cloud_transport.h fakes/Arduino.h $(wildcard ../*.h ../*.hpp)

test_cloud_dispatch_arduino: $(CLOUD_SOURCES) $(CLOUD_HEADERS)
	$(CXX) $(CXXFLAGS) -Wno-unused-parameter $(SANITIZER_FLAGS) -Ifakes -DARDUINO=10800 -DESP8266 \
		-include fakes/cloud_transport.h $(CLOUD_SOURCES) -Wl,--wrap=malloc -o $@

test_cloud_dispatch_linux: $(CLOUD_SOURCES) $(CLOUD_HEADERS)
	$(CXX) $(CXXFLAGS) -Wno-unused-parameter $(SANITIZER_FLAGS) -include fakes/cloud_transport.h \
		$(CLOUD_SOURCES) -Wl,--wrap=malloc -o $@

LOCAL_SOURCES = test_local_headers.cpp ../OpenThingsFramework.cpp ../ForwardedRequest.cpp \
	../Request.cpp ../Response.cpp ../StringBuilder.cpp ../HttpParser.cpp

test_local_headers_arduino: $(LOCAL_SOURCES) $(CLOUD_HEADERS)
	$(CXX) $(CXXFLAGS) -Wno-unused-parameter $(SANITIZER_FLAGS) -Ifakes -DARDUINO=10800 -DESP8266 \
		-include fakes/cloud_transport.h $(LOCAL_SOURCES) -o $@

test_local_headers_linux: $(LOCAL_SOURCES) $(CLOUD_HEADERS)
	$(CXX) $(CXXFLAGS) -Wno-unused-parameter $(SANITIZER_FLAGS) -include fakes/cloud_transport.h \
		$(LOCAL_SOURCES) -o $@

test_http_parser: test_http_parser.cpp ../HttpParser.cpp ../HttpParser.h
	$(CXX) $(CXXFLAGS) test_http_parser.cpp ../HttpParser.cpp -o $@

test_etherport: test_etherport.cpp ../etherport.cpp ../etherport.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) test_etherport.cpp ../etherport.cpp \
		-lssl -lcrypto -o $@

test_forwarded_request: test_forwarded_request.cpp ../ForwardedRequest.cpp ../ForwardedRequest.h \
	../Request.cpp ../Request.h ../StringBuilder.cpp ../StringBuilder.hpp ../LinkedMap.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) test_forwarded_request.cpp \
		../ForwardedRequest.cpp ../Request.cpp ../StringBuilder.cpp -o $@

test_request: test_request.cpp ../Request.cpp ../Request.h ../StringBuilder.cpp ../StringBuilder.hpp ../LinkedMap.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) test_request.cpp ../Request.cpp \
		../StringBuilder.cpp -o $@

test_string_builder: test_string_builder.cpp ../StringBuilder.cpp ../StringBuilder.hpp
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) test_string_builder.cpp \
		../StringBuilder.cpp -o $@

clean:
	rm -f test_reconnect_loopback
	rm -f test_websocket_wss_esp32 test_wss_adoption
	rm -f test_http_parser test_etherport test_forwarded_request test_request test_string_builder \
		test_cloud_dispatch_arduino test_cloud_dispatch_linux test_local_headers_arduino test_local_headers_linux \
		test_websocket_reconnect test_websocket_reconnect_esp32
	rm -f test_cloud_pause_arduino test_websocket_pause_esp8266

test_cloud_pause_arduino: $(CLOUD_SOURCES) $(CLOUD_HEADERS)
	$(CXX) $(CXXFLAGS) -Wno-unused-parameter $(SANITIZER_FLAGS) -Ifakes -DARDUINO=10800 -DESP8266 -DOTF_SECURE_CLOUD \
		-include fakes/cloud_transport.h $(CLOUD_SOURCES) -Wl,--wrap=malloc -o $@

test_websocket_pause_esp8266: test_websocket_reconnect.cpp fakes/reconnect/WebSocketsClient.h fakes/Arduino.h ../Websocket.cpp ../Websocket.h ../ReconnectPolicy.h ../SecureCloudConfig.h
	$(CXX) $(CXXFLAGS) $(SANITIZER_FLAGS) -Ifakes/reconnect -Ifakes -DARDUINO=10800 -DESP8266 -DOTF_SECURE_CLOUD \
		test_websocket_reconnect.cpp ../Websocket.cpp -o $@
