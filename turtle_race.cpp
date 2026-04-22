#include <SFML/Graphics.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <random>
#include <string>

struct Turtle {
    std::string name;
    sf::Color shell, skin;
    float x, y, speed, stamina, sway;
};

bool loadFont(sf::Font& font) {
    for (const char* path : {"/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
                             "/usr/share/fonts/truetype/freefont/FreeSans.ttf",
                             "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf"}) {
        if (font.openFromFile(path)) return true;
    }
    return false;
}

void drawTurtle(sf::RenderWindow& window, const Turtle& t) {
    float bob = std::sin(t.sway) * 4.f, kick = std::sin(t.sway * 2.2f) * 5.f;
    sf::CircleShape shadow(36.f); shadow.setOrigin({36.f, 12.f}); shadow.setScale({1.3f, 0.35f});
    shadow.setPosition({t.x + 10.f, t.y + 38.f}); shadow.setFillColor({0, 0, 0, 70}); window.draw(shadow);
    for (int i = 0; i < 4; ++i) {
        sf::RectangleShape leg({16.f, 7.f}); leg.setOrigin({3.f, 3.5f});
        leg.setPosition({t.x - 14.f + i * 13.f, t.y + 18.f + (i % 2 ? kick : -kick) * 0.25f});
        leg.setRotation(sf::degrees((i < 2 ? -18.f : 18.f) + (i % 2 ? kick : -kick) * 0.8f));
        leg.setFillColor(t.skin); window.draw(leg);
    }
    sf::CircleShape shell(30.f); shell.setOrigin({30.f, 30.f}); shell.setScale({1.28f, 0.96f});
    shell.setPosition({t.x, t.y + bob}); shell.setFillColor(t.shell); shell.setOutlineThickness(4.f);
    shell.setOutlineColor({78, 85, 54}); window.draw(shell);
    sf::CircleShape ring(19.f); ring.setOrigin({19.f, 19.f}); ring.setScale({1.2f, 0.86f});
    ring.setPosition({t.x, t.y + bob}); ring.setFillColor(sf::Color::Transparent);
    ring.setOutlineThickness(4.f); ring.setOutlineColor({190, 230, 130, 170}); window.draw(ring);
    sf::CircleShape head(13.f); head.setOrigin({13.f, 13.f}); head.setPosition({t.x + 38.f, t.y - 6.f + bob});
    head.setFillColor(t.skin); window.draw(head);
    sf::CircleShape eye(3.f); eye.setOrigin({3.f, 3.f}); eye.setPosition({t.x + 42.f, t.y - 9.f + bob});
    eye.setFillColor({18, 25, 20}); window.draw(eye);
}

int main() {
    sf::RenderWindow window(sf::VideoMode({1100u, 620u}), "Turtle Grand Prix");
    window.setFramerateLimit(60);
    sf::Font font; bool hasFont = loadFont(font);
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> pulse(0.f, 1.f);
    std::array<Turtle, 2> turtles = {{
        {"Moss", {101, 156, 74}, {191, 213, 148}, 130.f, 272.f, 1.05f, 1.f, 0.f},
        {"Coral", {204, 122, 82}, {238, 198, 156}, 130.f, 394.f, 1.0f, 1.f, 1.2f}
    }};
    sf::Clock clock; float time = 0.f, finishX = 944.f; int winner = -1;

    auto text = [&](const std::string& s, unsigned size, sf::Vector2f p, sf::Color c, bool center = false) {
        if (!hasFont) return;
        sf::Text label(font, s, size); label.setFillColor(c); label.setOutlineThickness(3.f);
        label.setOutlineColor({0, 0, 0, 110});
        if (center) { auto b = label.getLocalBounds(); label.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f}); }
        label.setPosition(p); window.draw(label);
    };

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) if (event->is<sf::Event::Closed>()) window.close();
        float dt = clock.restart().asSeconds(); time += dt; bool racing = time >= 3.f && winner < 0;
        if (racing) {
            float step = dt * 60.f;
            for (int i = 0; i < 2; ++i) {
                auto& t = turtles[i]; float push = pulse(rng);
                t.sway += dt * (6.5f + push * 3.f);
                t.speed = std::clamp(t.speed + (0.03f + push * 0.055f) * t.stamina * step
                                   - (0.018f + t.speed * 0.012f) * step + 0.05f * std::sin(t.sway * 1.7f), 0.9f, 3.4f);
                t.x += t.speed * 2.35f * step;
                t.stamina = std::max(0.58f, t.stamina - dt * (0.05f + push * 0.03f));
                if (t.x >= finishX) winner = i;
            }
        }

        window.clear({140, 203, 239});
        sf::CircleShape sun(46.f); sun.setPosition({900.f, 42.f}); sun.setFillColor({255, 232, 130}); window.draw(sun);
        sf::RectangleShape hill({1100.f, 180.f}); hill.setPosition({0.f, 110.f}); hill.setFillColor({132, 187, 88}); window.draw(hill);
        for (int x = 70; x < 1020; x += 26) {
            sf::CircleShape crowd(7.f); crowd.setPosition({static_cast<float>(x), 116.f + (x % 52 ? 0.f : 10.f)});
            crowd.setFillColor(x % 78 ? sf::Color(244, 90, 90) : sf::Color(250, 227, 92)); window.draw(crowd);
        }
        sf::RectangleShape track({1000.f, 310.f}); track.setPosition({50.f, 190.f}); track.setFillColor({181, 126, 78}); window.draw(track);
        sf::RectangleShape lane1({1000.f, 7.f}), lane2({1000.f, 7.f}), edge({1000.f, 8.f});
        lane1.setPosition({50.f, 305.f}); lane2.setPosition({50.f, 428.f}); edge.setPosition({50.f, 190.f});
        lane1.setFillColor({230, 205, 163}); lane2.setFillColor({230, 205, 163}); edge.setFillColor({95, 64, 38});
        window.draw(edge); edge.setPosition({50.f, 492.f}); window.draw(edge); window.draw(lane1); window.draw(lane2);
        for (int i = 0; i < 8; ++i) {
            sf::RectangleShape flag({18.f, 38.f}); flag.setPosition({946.f + (i % 2) * 18.f, 206.f + i * 38.f});
            flag.setFillColor(i % 2 ? sf::Color::White : sf::Color(42, 42, 42)); window.draw(flag);
        }

        drawTurtle(window, turtles[0]); drawTurtle(window, turtles[1]);
        sf::RectangleShape hud({1100.f, 62.f}); hud.setFillColor({26, 48, 44, 190}); window.draw(hud);
        text("TURTLE GRAND PRIX", 28, {28.f, 14.f}, sf::Color::White);
        text(turtles[0].name + "  speed " + std::to_string(int(turtles[0].speed * 40)),
             18, {32.f, 70.f}, {235, 248, 224});
        text(turtles[1].name + "  speed " + std::to_string(int(turtles[1].speed * 40)),
             18, {32.f, 96.f}, {255, 235, 224});

        if (winner >= 0) {
            sf::RectangleShape banner({460.f, 118.f}); banner.setOrigin({230.f, 59.f}); banner.setPosition({550.f, 82.f});
            banner.setFillColor({23, 36, 30, 210}); window.draw(banner);
            text("WINNER", 30, {550.f, 52.f}, {255, 233, 115}, true);
            text(turtles[winner].name, 42, {550.f, 95.f}, sf::Color::White, true);
        } else if (time < 3.8f) {
            sf::RectangleShape fade({1100.f, 620.f}); fade.setFillColor({0, 0, 0, 75}); window.draw(fade);
            std::string s = time < 3.f ? std::to_string(3 - static_cast<int>(time)) : "GO!";
            text(s, time < 3.f ? 150 : 118, {550.f, 290.f}, time < 3.f ? sf::Color::White : sf::Color(164, 255, 156), true);
        }

        window.display();
    }
}
