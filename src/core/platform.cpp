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
