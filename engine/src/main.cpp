#include "milx/core/application.hpp"
#include "milx/core/log.hpp"

int main() {
    milx::Log::info("MILX Engine starting");
    milx::Application app;
    if (!app.initialize()) {
        milx::Log::error("Application initialization failed");
        return 1;
    }
    app.run();
    app.shutdown();
    milx::Log::info("MILX Engine stopped");
    return 0;
}
