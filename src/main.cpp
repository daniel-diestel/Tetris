#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Audio.hpp>
#include <optional>
#include <random>
#include <iostream>
#include "Config.hpp"
#include "Board.hpp"
#include "Tetromino.hpp"
#include "TetrominoBag.hpp"
#include "Renderer.hpp"
#include "GhostTetromino.hpp"
#include "GameState.hpp"
#include "GravityTable.hpp"
#include "HighscoreManager.hpp"
#include <filesystem>
#include <mach-o/dyld.h>
#include <limits.h>
#include <cstdlib>

std::filesystem::path getResourcePath()
{
    char path[PATH_MAX];
    uint32_t size = sizeof(path);

    _NSGetExecutablePath(path, &size);

    std::filesystem::path executable = std::filesystem::canonical(path);

    return executable.parent_path().parent_path() / "Resources";
}

std::filesystem::path getSavePath()
{
    const char *home = std::getenv("HOME");

    auto path = std::filesystem::path(home) / "Library/Application Support/Tetris";

    std::filesystem::create_directories(path);

    return path / "highscore.json";
}

#include "Arcade.hpp"
#include <algorithm>

int main()
{
    const auto assets = getResourcePath() / "assets";
    const auto save = getSavePath();
    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Tetris",
                            sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);
    Renderer renderer;
    const auto fontPath = assets / "fonts/Minecraft.ttf";
    sf::Font font(fontPath);
    if (!renderer.loadTextures(assets / "images/minos.png", assets / "images/board.png",
                               assets / "images/ghost_minos.png") ||
        !renderer.loadFont(fontPath))
        return 1;

    Movement movement(save.parent_path());
    Audio sound(assets / "audio", save.parent_path());
    HighscoreManager highscore(save.string());
    Board board;
    GameState game;
    TetrominoBag bag;
    Tetromino piece(bag.getNextTetromino());
    std::optional<Tetromino> hold;
    bool held = false;
    Impact impact;
    Mode mode = Mode::Home, parent = Mode::Home;
    int selected = 0;
    float gravity = 0, lock = 0, repeat = 0;
    int direction = 0;
    bool down = false;
    using Key = sf::Keyboard::Key;

    auto menu = [&](Mode next) {
        mode = next;
        selected = 0;
        direction = 0;
        down = false;
    };
    auto spawn = [&](TetrominoType type) {
        piece = Tetromino(type);
        gravity = lock = 0;
        if (board.isGameOver(piece))
        {
            menu(Mode::Over);
            sound.click(.48f);
            return;
        }
        // Show the incoming piece immediately if there is space.
        Tetromino visible = piece;
        visible.move(0, 1);
        if (board.isValidPosition(visible))
            piece = visible;
    };
    auto start = [&] {
        board.resetBoard();
        game = GameState();
        bag = TetrominoBag();
        hold.reset();
        held = false;
        impact = Impact();
        menu(Mode::Play);
        spawn(bag.getNextTetromino());
    };
    auto land = [&](bool hard) {
        int from = piece.getMinos()[0].y;
        if (hard)
            piece = computeGhostPiece(board, piece);
        board.lockTetromino(piece);
        impact = {0, piece.getMinos(), board.clearCompletedLines(), piece.getMinos()[0].y - from};
        if (!impact.rows.empty())
        {
            int count = static_cast<int>(impact.rows.size());
            game.addClearedLines(count);
            game.addScore(count);
            highscore.saveHighscore(game.getScore());
            sound.clear.setPitch(1.f + .08f * (count - 1));
            sound.clear.play();
        }
        else
        {
            sound.drop.setPitch(hard ? 1.f : .84f);
            sound.drop.play();
        }
        held = false;
        spawn(bag.getNextTetromino());
    };
    auto move = [&](int dx, int dy) {
        auto next = piece;
        next.move(dx, dy);
        if (!board.isValidPosition(next))
            return false;
        piece = next;
        lock = 0;
        return true;
    };
    auto keyPressed = [&](Key key) {
        if (mode == Mode::Play)
        {
            if (key == Key::P || key == Key::Escape)
            {
                menu(Mode::Pause);
                sound.click(.8f);
            }
            else if (key == Key::Left || key == Key::Right)
            {
                direction = key == Key::Left ? -1 : 1;
                move(direction, 0);
                repeat = movement.delay();
            }
            else if (key == Key::Down)
            {
                down = true;
                move(0, 1);
                gravity = 0;
            }
            else if (key == Key::Up || key == Key::X)
            {
                auto before = piece.getRotationState();
                piece.rotate(board, key == Key::Up ? RotationDirection::CW : RotationDirection::CCW);
                if (before != piece.getRotationState())
                {
                    lock = 0;
                    sound.click(1.45f);
                }
            }
            else if (key == Key::Space)
                land(true);
            else if (key == Key::C && !held)
            {
                auto type = hold ? hold->getType() : bag.getNextTetromino();
                hold.emplace(piece.getType());
                held = true;
                sound.click(1.18f);
                spawn(type);
            }
            return;
        }
        if (key == Key::Up || key == Key::Down)
        {
            const int rows = menuRows(mode);
            selected = (selected + (key == Key::Up ? rows - 1 : 1)) % rows;
            sound.click();
        }
        else if (mode == Mode::Settings)
        {
            if (key == Key::Escape || (selected == 3 && key == Key::Enter))
            {
                menu(parent);
                selected = 1;
                sound.click(.85f);
            }
            else if (selected < 3 && (key == Key::Left || key == Key::Right))
            {
                const int step = key == Key::Left ? -1 : 1;
                if (selected == 2)
                {
                    movement.adjust(step);
                    sound.click();
                }
                else
                    sound.adjust(selected, step * 10);
            }
        }
        else if (mode == Mode::Pause && (key == Key::P || key == Key::Escape))
            menu(Mode::Play);
        else if (mode == Mode::Over && key == Key::R)
            start();
        else if (key == Key::Enter)
        {
            sound.click(1.22f);
            if (selected == 1)
            {
                parent = mode;
                menu(Mode::Settings);
            }
            else if (selected == 2)
            {
                if (mode == Mode::Home)
                    window.close();
                else
                    menu(Mode::Home);
            }
            else if (mode == Mode::Pause)
                menu(Mode::Play);
            else
                start();
        }
    };
    auto update = [&](float dt) {
        if (mode != Mode::Play)
            return;
        impact.age += dt;
        if (direction && (repeat -= dt) <= 0)
        {
            move(direction, 0);
            repeat += movement.interval();
        }
        float interval = GravityTable::getGravity(game.getLevel());
        if (down)
            interval = std::min(interval, .05f);
        gravity += dt;
        while (gravity >= interval)
        {
            gravity -= interval;
            move(0, 1);
        }
        auto below = piece;
        below.move(0, 1);
        if (board.isValidPosition(below))
            lock = 0;
        else if ((lock += dt) >= .5f)
            land(false);
    };
    sf::Clock frame, elapsed;
    auto draw = [&] {
        bool home = mode == Mode::Home || (mode == Mode::Settings && parent == Mode::Home);
        window.clear(sf::Color(13, 10, 39));
        if (!home)
        {
            renderer.draw(window, board, piece, computeGhostPiece(board, piece), bag.getQueue(), hold, game,
                          highscore);
            impact.draw(window);
        }
        if (mode != Mode::Play)
            drawMenu(window, font, mode, selected, highscore.loadHighscore(), game.getScore(), sound, movement,
                     elapsed.getElapsedTime().asSeconds(), home);
    };
    while (window.isOpen())
    {
        float dt = std::min(.1f, frame.restart().asSeconds());
        while (auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            if (event->is<sf::Event::FocusLost>() && mode == Mode::Play)
                menu(Mode::Pause);
            if (auto key = event->getIf<sf::Event::KeyPressed>())
                keyPressed(key->code);
            if (auto key = event->getIf<sf::Event::KeyReleased>())
            {
                if ((key->code == Key::Left && direction < 0) || (key->code == Key::Right && direction > 0))
                    direction = 0;
                if (key->code == Key::Down)
                    down = false;
            }
            if (!window.isOpen())
                return 0;
        }
        update(dt);
        draw();
        window.display();
    }
}
