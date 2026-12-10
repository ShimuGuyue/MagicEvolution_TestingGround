#include "core/platform.hpp"

#include <cstdint>

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN // 精简 windows.h
    #ifndef NOMINMAX
        #define NOMINMAX // 阻止 windows.h 定义 min、max 两个宏
    #endif
    #include <windows.h>
#endif

namespace core
{
    void enable_high_dpi_awareness()
    {
    #ifdef _WIN32
        // DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 的值为 (DPI_AWARENESS_CONTEXT)-4。
        // 用 GetProcAddress 动态取，避免依赖 SDK 版本宏（Win10 1703 以下没有该入口）。
        constexpr std::intptr_t PER_MONITOR_AWARE_V2 = -4;
        using SetDpiContextFn = BOOL(WINAPI*)(void*);

        if (const HMODULE user32_module = ::GetModuleHandleW(L"user32.dll"))
        {
            const auto set_context = reinterpret_cast<SetDpiContextFn>(
                reinterpret_cast<void*>(
                    ::GetProcAddress(user32_module, "SetProcessDpiAwarenessContext")));
            if (set_context != nullptr
                && set_context(reinterpret_cast <void*>(PER_MONITOR_AWARE_V2)) != FALSE)
                return;
        }

        ::SetProcessDPIAware(); // Vista+ 的 system-DPI aware，作为兜底
    #endif
    }

    void setup_console_utf8()
    {
    #ifdef _WIN32
        // 输出端决定日志显示，输入端让后续可能的中文输入同样按 UTF-8 解释。
        // 失败时（例如 stdout 被重定向且没有控制台）无需处理：那时也不存在代码页问题。
        ::SetConsoleOutputCP(CP_UTF8);
        ::SetConsoleCP(CP_UTF8);
    #endif
    }

} // namespace core
