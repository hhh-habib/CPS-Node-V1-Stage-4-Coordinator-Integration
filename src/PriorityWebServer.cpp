#include "PriorityWebServer.h"

#include "NodeConfig.h"

void PriorityWebServer::handleClient() {
  if (_currentStatus == HC_NONE) {
    _currentClient = _server.available();
    if (!_currentClient) {
      if (_nullDelay) delay(1);
      return;
    }

    static_cast<Stream&>(_currentClient).setTimeout(
        NodeConfig::HTTP_REQUEST_PARSE_TIMEOUT_MS);
    _currentClient.setNoDelay(true);
    _currentStatus = HC_WAIT_READ;
    _statusChange = millis();
  }

  bool keepCurrentClient = false;
  bool callYield = false;
  if (_currentClient.connected()) {
    switch (_currentStatus) {
      case HC_NONE:
        break;
      case HC_WAIT_READ:
        if (_currentClient.available()) {
          const uint32_t parseStartedMs = millis();
          if (_parseRequest(_currentClient)) {
            _currentClient.setTimeout(HTTP_MAX_SEND_WAIT / 1000);
            _contentLength = CONTENT_LENGTH_NOT_SET;
            _handleRequest();
          } else if (millis() - parseStartedMs >=
                     NodeConfig::HTTP_REQUEST_PARSE_TIMEOUT_MS) {
            ++timeoutCount_;
            ++parserTimeoutCount_;
          }
        } else {
          if (millis() - _statusChange <= HTTP_MAX_DATA_WAIT) {
            keepCurrentClient = true;
          } else {
            ++timeoutCount_;
          }
          callYield = true;
        }
        break;
      case HC_WAIT_CLOSE:
        if (millis() - _statusChange <= HTTP_MAX_CLOSE_WAIT) {
          keepCurrentClient = true;
          callYield = true;
        }
        break;
    }
  }

  if (!keepCurrentClient) {
    _currentClient = WiFiClient();
    _currentStatus = HC_NONE;
    _currentUpload.reset();
    _currentRaw.reset();
  }
  if (callYield) yield();
}
