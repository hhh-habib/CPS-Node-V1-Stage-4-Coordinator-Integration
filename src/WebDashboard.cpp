#include "WebDashboard.h"

#include "CpsDashboardAssets.h"
#include "WebDashboardAssets.h"

void WebDashboard::registerRoutes(WebServer& server) {
  server.on("/", HTTP_GET, [&server]() {
    server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    server.send_P(200, "text/html", DASHBOARD_HTML);
  });
  server.on("/dashboard.css", HTTP_GET, [&server]() {
    server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    server.send_P(200, "text/css", DASHBOARD_CSS);
  });
  server.on("/dashboard.js", HTTP_GET, [&server]() {
    server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    server.send_P(200, "application/javascript", DASHBOARD_JS);
  });
  server.on("/cps", HTTP_GET, [&server]() {
    server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    server.send_P(200, "text/html", CPS_DASHBOARD_HTML);
  });
  server.on("/cps.css", HTTP_GET, [&server]() {
    server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    server.send_P(200, "text/css", CPS_DASHBOARD_CSS);
  });
  server.on("/cps.js", HTTP_GET, [&server]() {
    server.sendHeader("Cache-Control", "no-store, no-cache, must-revalidate");
    server.send_P(200, "application/javascript", CPS_DASHBOARD_JS);
  });
}
