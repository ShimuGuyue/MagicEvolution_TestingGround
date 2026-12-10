#pragma once

namespace core
{
    /**
     * @brief 让进程声明 DPI 感知级别为 Per-Monitor V2 (Win10 1703+)，使窗口按真实像素渲染。
     */
    void enable_high_dpi_awareness();

    /**
     * @brief 把控制台的输入/输出代码页切成 UTF-8（65001）。
     */
    void setup_console_utf8();

} // namespace core
