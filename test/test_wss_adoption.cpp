#include "Websocket.h"
#include <cassert>
#include <cstdio>

namespace ReconnectTest {
uint32_t now, connectDuration, cleanupDuration;
Peer peer;
std::vector<uint32_t> attempts, disconnects;
}
using namespace ReconnectTest;
uint32_t millis() { return now; }
uint32_t esp_random() { return 0x374b08a5; }
long secureRandom(long maximum) { return esp_random() % maximum; }
FakeESP ESP;

const char *cloudTrustAnchors() { return "roots"; }
static bool ready = true;
bool cloudSetupReady() { return ready; }
// Worker model: one slot, result becomes available `latency` ms after start.
static uint32_t lastId, started, taken, abandoned, startedAt, latency = 1500;
static bool withSocket = true, inFlight = false;
uint32_t startCloudSocket(const char *, uint16_t) {
  assert(!inFlight);
  inFlight = true; startedAt = now;
  ++started;
  return ++lastId;
}
bool takeCloudSocket(uint32_t id, NetworkClientSecure *&s) {
  assert(id == lastId && inFlight);
  if (uint32_t(now - startedAt) < latency) return false;
  s = withSocket ? new NetworkClientSecure : nullptr;
  inFlight = false; ++taken;
  return true;
}
void abandonCloudSocket(uint32_t id) { assert(id == lastId && inFlight); inFlight = false; ++abandoned; }

class Client : public WebsocketClient {
public:
  void tick() { advancePeer(); poll(); }
  void dropTcp() { tcpUp = false; }
  unsigned upgrades() const { return adopted; }
  unsigned failures() const { return failed; }
  bool connected() const { return _client.status == WSC_CONNECTED; }
  bool hasSsl() const { return _client.ssl != nullptr; }
};
static void run(Client &c, uint32_t ms) {
  uint32_t end = now + ms;
  while (int32_t(now - end) < 0) { c.tick(); now += 10; }
}
static void resetAll() {
  now = 60000; peer = Peer::Healthy; connectDuration = cleanupDuration = 0;
  attempts.clear(); disconnects.clear();
  started = taken = abandoned = 0; withSocket = true; inFlight = false; latency = 1500;
}

int main() {
  setvbuf(stdout, nullptr, _IONBF, 0);
  // A. Verified socket adopted, upgraded, then lost and replaced by the worker.
  resetAll();
  {
    Client c;
    c.connectSecure("ws.example", 443, "/socket");
    c.setReconnectInterval(5000);
    c.enableHeartbeat(15000, 5000, 1);
    run(c, 20000);
    assert(started == 1 && taken == 1 && c.upgrades() == 1 && c.connected() && c.hasSsl());
    c.dropTcp();
    run(c, 30000);
    assert(started == 2 && c.upgrades() == 2 && c.connected() && attempts.empty());
  }
  // B. Worker reports failure: one backoff step per attempt, as for refused ws://.
  resetAll();
  {
    Client c;
    withSocket = false; latency = 0;
    c.connectSecure("ws.example", 443, "/socket");
    c.setReconnectInterval(5000);
    run(c, 900000);
    assert(started >= 8 && started <= 13 && c.failures() == taken && attempts.empty());
  }
  // C. close(true) while a job is in flight, and while connected (closeCloud path).
  resetAll();
  {
    Client c;
    latency = 8000;
    c.connectSecure("ws.example", 443, "/socket");
    c.setReconnectInterval(5000);
    run(c, 7000);
    assert(started == 1 && inFlight);
    c.close(true);
    assert(abandoned == 1 && !inFlight);
    latency = 0;
    run(c, 30000);
    assert(c.connected());
    c.close(true);                 // adopted SSL object must be freed (ASan)
    assert(!c.hasSsl());
    run(c, 30000);
    assert(c.connected() && abandoned == 1);
  }
  resetAll();
  {
    Client c;
    ready = false;
    c.connectSecure("ws.example", 443, "/socket");
    c.setReconnectInterval(5000);
    run(c, 900000);
    assert(started == 0 && attempts.empty());
    ready = true;
    run(c, 5010);
    assert(started == 1);
  }
  puts("PASS WSS socket adoption, readiness, failure pacing and cancellation");
}
