#include "app/Application.hpp"

#include "infra/Config.hpp"

int main(int argc, char** argv) {
    auto config = infra::Config::Default();
    app::Application application(config);
    return application.Run(argc, argv);
}
