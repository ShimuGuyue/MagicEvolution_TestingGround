#include "core/font.hpp"

#include <filesystem>
#include <format>
#include <iostream>
#include <system_error>

#include <boost/dll.hpp>

namespace
{
    /**
     * @brief 获取可执行文件所在目录。
     * @return 可执行文件所在目录。
     */
    std::filesystem::path executable_directory()
    {
        std::error_code ec;
        const std::filesystem::path exe_path = boost::dll::program_location(ec);
        if (!ec && !exe_path.empty())
            return exe_path.parent_path();

        const auto cwd = std::filesystem::current_path(ec);
        return ec ? std::filesystem::path{} : cwd;
    }

} // namespace

namespace core
{
    sf::Font load_ui_font()
    {
        // 单一字体来源：exe 旁的 assets/font/UI_font.ttf，不参与系统字体探测。
        const auto font_path = executable_directory() / "assets" / "font" / "UI_font.ttf";

        std::error_code ec;
        if (!std::filesystem::exists(font_path, ec))
        {
            std::cerr << std::format("找不到 UI 字体文件：{}\n", font_path.string());
            return sf::Font{};
        }

        sf::Font font;
        if (!font.openFromFile(font_path))
            std::cerr << "UI 字体文件无法解析：" << font_path.string() << '\n';

        return font;
    }

} // namespace core
