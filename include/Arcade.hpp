#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <filesystem>
#include "Board.hpp"

enum class Mode
{
    Home,
    Play,
    Pause,
    Over,
    Settings
};

struct Movement
{
    explicit Movement(const std::filesystem::path &save);
    void adjust(int step);
    int level() const { return sensitivity; }
    // Level 5 keeps the original 160 ms delay and 70 ms repeat interval.
    float delay() const { return .16f - (sensitivity - 5) * .016f; }
    float interval() const { return .07f - (sensitivity - 5) * .008f; }

  private:
    std::filesystem::path file;
    int sensitivity = 5;
};

constexpr int menuRows(Mode mode) { return mode == Mode::Settings ? 4 : 3; }

struct Audio
{
    explicit Audio(const std::filesystem::path &assets, const std::filesystem::path &save);
    void apply();
    void adjust(int row, int delta);
    void click(float pitch = 1.f);

    std::filesystem::path file;
    int musicLevel = 30, effects = 50;
    sf::Music music;
    sf::SoundBuffer hit, sparkle, blip;
    sf::Sound drop{hit}, clear{sparkle}, tick{blip};
};

struct Impact
{
    float age = 1;
    std::array<Mino, 4> cells{};
    std::vector<int> rows;
    int distance = 0;
    void draw(sf::RenderTarget &target) const;
};

void drawMenu(sf::RenderTarget &target, const sf::Font &font, Mode mode, int selected, int record, int score,
              const Audio &sound, const Movement &movement, float time, bool home);
