#include <cairn/core/Window.hpp>
#include <cairn/core/Logger.hpp>
#include <cairn/core/Result.hpp>

using namespace cairn;

int main()
{
    // Logger
    core::ConsoleSink console(core::LogLevel::Trace);
    std::vector<core::ISink*> sinks = {&console};
    core::Logger::init(sinks);

    // Window
    core::Window window(core::WindowSpecification{
        .Title = "Test window",
        .Width = 1280, // NOLINT
        .Height = 720, // NOLINT
    });

    // Testing ground
    core::Success<int> suc = core::Success(10);
    core::Result<int, std::string> res = suc;

    CAIRN_LOG_INFO("{0}", res.value());

    core::Success<int> suc2 = core::Success(20);
    core::Result<int, std::string> res2 = suc2;

    CAIRN_LOG_INFO("{0}", res2.map([](int a) { return a * 2; }).value());

    CAIRN_UNREACHABLE();
    return 0;
}
