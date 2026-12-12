#pragma once

#include <SFML/Graphics/Font.hpp>

namespace core
{
    /**
     * @brief 加载 UI 字体。
     * @details 读取可执行文件旁的 `assets/font/UI_font.ttf`。
     * @return 字体资源容器 sf::Font。
     */
    [[nodiscard]] sf::Font load_ui_font();

} // namespace core
