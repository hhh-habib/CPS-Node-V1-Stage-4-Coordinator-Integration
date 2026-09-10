#pragma once

#include <WebServer.h>

class PriorityWebServer final : public WebServer {
 public:
  explicit PriorityWebServer(int port = 80) : WebServer(port) {}
  void handleClient() override;
  uint32_t timeoutCount() const { return timeoutCount_; }
  uint32_t parserTimeoutCount() const { return parserTimeoutCount_; }

 private:
  uint32_t timeoutCount_ = 0;
  uint32_t parserTimeoutCount_ = 0;
};
