#include "Arcade.hpp"
#include <cmath>
#include <fstream>
#include <algorithm>

Movement::Movement(const std::filesystem::path &save) : file(save / "sensitivity.txt")
{
    int saved;
    if (std::ifstream(file) >> saved)
        sensitivity = std::clamp(saved, 1, 10);
}

void Movement::adjust(int step)
{
    sensitivity = std::clamp(sensitivity + step, 1, 10);
    std::ofstream(file) << sensitivity;
}

Audio::Audio(const std::filesystem::path &assets, const std::filesystem::path &save)
    : file(save / "volume.txt"), music(assets / "Tetris_Theme_Loop.ogg"), hit(assets / "drop.wav"),
      sparkle(assets / "clear.wav"), blip(assets / "tick.wav")
{
    int m, e;
    if (std::ifstream(file) >> m >> e)
    {
        musicLevel = std::clamp(m, 0, 100);
        effects = std::clamp(e, 0, 100);
    }
    apply();
    music.setLooping(true);
    music.play();
}

void Audio::apply()
{
    music.setVolume(musicLevel);
    drop.setVolume(effects * .68f);
    clear.setVolume(effects * .8f);
    tick.setVolume(effects * .45f);
}

void Audio::adjust(int row, int delta)
{
    int &value = row == 0 ? musicLevel : effects;
    value = std::clamp(value + delta, 0, 100);
    apply();
    std::ofstream(file) << musicLevel << ' ' << effects;
    if (row == 1)
        click();
}

void Audio::click(float pitch)
{
    tick.setPitch(pitch);
    tick.play();
}

namespace
{
using C = sf::Color;
const C ink(13, 10, 39), panel(25, 20, 61), mint(54, 246, 228), gold(255, 209, 71), lilac(178, 171, 233),
    violet(130, 92, 245), white(246, 245, 255);
void box(sf::RenderTarget &w, float x, float y, float width, float height, C color)
{
    sf::RectangleShape r({width, height});
    r.setPosition({std::round(x), std::round(y)});
    r.setFillColor(color);
    w.draw(r);
}

void bevel(sf::RenderTarget &w, int x, int y, int width, int height, C c)
{
    box(w, x + 6, y, width - 12, height, c);
    box(w, x, y + 6, width, height - 12, c);
}

void sky(sf::RenderTarget &w, float time)
{
    w.clear(ink);
    for (int i = 0; i < 85; ++i)
    {
        int x = (i * 173 + 19) % 600, y = (i * i * 31 + 97 * i + 26) % 570;
        if (x > 65 && x < 535 && y > 85 && y < 535)
            continue;
        C c(114, 105, 207, static_cast<uint8_t>(135 + 75 * std::sin(time * 2 + i)));
        box(w, x, y, 3, 3, c);
        if (i % 9 == 0)
        {
            box(w, x - 4, y, 11, 3, gold);
            box(w, x, y - 4, 3, 11, gold);
        }
    }
    // Pixel skyline
    for (int i = 0; i < 30; i++)
    {
        int h = 1 + ((i * 17 + i * i * 3) % 4) + std::max(0, 6 - std::min(i, 29 - i));
        for (int j = 0; j < h; j++)
        {
            int y = 620 - 20 * (j + 1);
            box(w, i * 20, y, 18, 18, C(47, 32, 101));
            box(w, i * 20, y, 18, 3, j == h - 1 ? violet : C(69, 47, 146));
        }
    }
}

void logo(sf::RenderTarget &w)
{
    const int glyphs[][7] = {{31, 31, 4, 4, 4, 4, 4}, {31, 16, 16, 30, 16, 16, 31},
                             {31, 31, 4, 4, 4, 4, 4}, {30, 17, 17, 30, 20, 18, 17},
                             {31, 4, 4, 4, 4, 4, 31}, {31, 16, 16, 31, 1, 1, 31}};
    const C colors[] = {mint, C(84, 166, 255), C(181, 114, 255), C(255, 103, 173), gold, mint};
    for (int k = 0; k < 6; k++)
        for (int y = 0; y < 7; y++)
            for (int x = 0; x < 5; x++)
                if (glyphs[k][y] & (16 >> x))
                {
                    int a = 73 + (6 * k + x) * 13, b = 98 + y * 13;
                    box(w, a, b + 7, 13, 13, C(65, 40, 141));
                    box(w, a, b, 13, 13, colors[k]);
                    box(w, a, b, 13, 3, C(255, 255, 255, 95));
                }
}
} // namespace

void drawMenu(sf::RenderTarget &w, const sf::Font &font, Mode mode, int selected, int record, int score,
              const Audio &sound, const Movement &movement, float time, bool home)
{
    auto label = [&](const std::string &str, int x, int y, int size, C color) {
        // The bundled bitmap font lacks German umlauts.
        auto title = sf::String::fromUtf8(str.begin(), str.end());
        std::vector<std::size_t> accents;
        for (std::size_t i = 0; i < title.getSize(); ++i)
            if (title[i] == U'ü' || title[i] == U'ä' || title[i] == U'Ä')
            {
                accents.push_back(i);
                title[i] = title[i] == U'ü' ? U'u' : title[i] == U'Ä' ? U'A' : U'a';
            }
        sf::Text text(font, title, size);
        auto bounds = text.getLocalBounds();
        text.setOrigin({std::round(bounds.position.x + bounds.size.x / 2),
                        std::round(bounds.position.y + bounds.size.y / 2)});
        text.setPosition({float(x), float(y)});
        text.setFillColor(color);
        w.draw(text);
        for (auto i : accents)
        {
            auto pos = text.findCharacterPos(i);
            auto glyph = font.getGlyph(title[i], size, false).bounds;
            for (float frac : {.25f, .75f})
                box(w, pos.x + glyph.position.x + glyph.size.x * frac - 1,
                    pos.y + size + glyph.position.y - 4, 2, 2, color);
        }
    };
    if (home)
        sky(w, time);
    else
        box(w, 0, 0, 600, 620, C(8, 5, 30, 198));
    bool settings = mode == Mode::Settings;
    if (mode == Mode::Home)
    {
        logo(w);
        label("REKORD   " + std::to_string(record), 300, 238, 21, gold);
    }
    else
    {
        bevel(w, 75, 116, 450, 400, violet);
        bevel(w, 79, 120, 442, 392, panel);
        label(settings ? "EINSTELLUNGEN" : mode == Mode::Pause ? "PAUSE" : "GAME OVER", 300, 179, 38, mint);
        if (settings)
            label(selected == 2 ? "Stein seitlich bewegen" : "Ton und Steuerung", 300, 220, 18, gold);
        else
            label("PUNKTE   " + std::to_string(score), 300, 230, 20, gold);
    }

    std::string options[] = {mode == Mode::Pause  ? "Weiterspielen"
                             : mode == Mode::Over ? "Noch einmal"
                                                  : "Spiel starten",
                             "Einstellungen", home ? "Beenden" : "Hauptmenü"};
    for (int i = 0; i < menuRows(mode); i++)
    {
        int y = settings ? 265 + 58 * i : 305 + 65 * i;
        bool active = selected == i;
        bevel(w, 115, y - 26, 370, 54, active ? C(13, 142, 163) : C(57, 44, 114));
        bevel(w, 115, y - 26, 370, 49, active ? mint : C(41, 32, 85));
        C fg = active ? ink : white;
        if (settings && i < 3)
        {
            int v = i == 2 ? movement.level() * 10 : (i ? sound.effects : sound.musicLevel);
            label(i == 2 ? "Sensibilität" : (i ? "Effekte" : "Musik"), 181, y - 2, i == 2 ? 17 : 20, fg);
            for (int j = 0; j < 10; j++)
                box(w, 245 + j * 15, y - 11, 12, 18, j * 10 < v ? fg : C(98, 92, 139, 145));
            label(i == 2 ? std::to_string(movement.level()) + "/10" : std::to_string(v) + "%", 440, y - 2, 18, fg);
        }
        else
        {
            if (active)
                for (int j = 0; j < 4; j++)
                    box(w, 141 + j * 3, y - 12 + j * 3, 3, 21 - 6 * j, ink);
            label(settings ? "Zurück" : options[i], 300, y - 2, 23, fg);
        }
    }
    label(settings ? "Links / Rechts   ändern     Esc   zurück"
                   : "Pfeiltasten   wählen     Enter   bestätigen",
          300, mode == Mode::Home ? 511 : 489, 16, lilac);
}

void Impact::draw(sf::RenderTarget &w) const
{
    if (age >= .22f)
        return;
    float t = age / .14f;
    if (t < 1)
        for (auto m : cells)
        {
            if (m.y < HIDDEN_ROWS)
                continue;
            float x = BOARD_OFFSET_LEFT_X + m.x * MINO_SIZE,
                  y = BOARD_OFFSET_Y + (m.y - HIDDEN_ROWS) * MINO_SIZE;
            float h = std::min(y - BOARD_OFFSET_Y, std::min(4, distance) * 30.f * (1 - t));
            box(w, x + 5, y - h, 20, h, C(125, 232, 255, uint8_t(46 * (1 - t))));
            box(w, x + 1, y + 1, 28, 28, C(255, 255, 255, uint8_t(98 * (1 - t))));
        }
    t = age / .22f;
    for (int row : rows)
    {
        if (row < HIDDEN_ROWS)
            continue;
        float y = BOARD_OFFSET_Y + (row - HIDDEN_ROWS) * MINO_SIZE + 15;
        for (int i = 0; i < 20; i++)
        {
            float x = BOARD_OFFSET_LEFT_X + 15 * i;
            box(w, x, y - 10 * (1 - t), 14, 20 * (1 - t), C(204, 255, 255, uint8_t(195 * (1 - t))));
            float dy = ((i * 13) % 31 - 15) * t;
            box(w, x + 5, y + dy, 4, 4, C(89, 255, 230, uint8_t(255 * (1 - t))));
        }
    }
}
