#include <SFML/Graphics.hpp>

int main()
{
    sf::RenderWindow window(sf::VideoMode({200, 200}), "SFML works!");
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);
    // 设置控制台日志编码。
    core::setup_console_utf8();
    // 设置进程 DPI 感知级别
    core::enable_high_dpi_awareness();

    // 加载 UI 字体。
    const sf::Font font = core::load_ui_font();
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear();
        window.draw(shape);
        window.display();
    }
}