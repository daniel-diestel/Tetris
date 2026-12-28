#pragma once
#include <string>

class HighscoreManager
{
public:
    HighscoreManager(const std::string& filename);

    int loadHighscore() const;
    void saveHighscore(int score);

private:
    std::string _filename;
    int record = 0;
};
