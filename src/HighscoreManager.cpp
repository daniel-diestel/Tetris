#include <fstream>
#include "HighscoreManager.hpp"
#include "external/json.hpp"

HighscoreManager::HighscoreManager(const std::string& filename) : _filename(filename)
{
    std::ifstream file(_filename);
    if (!file)
        return;

    auto data = nlohmann::json::parse(file, nullptr, false);
    if (!data.is_object() || !data["highscore"].is_number_integer())
        return;
    record = std::max(0, data["highscore"].get<int>());
}

int HighscoreManager::loadHighscore() const
{
    return record;
}

void HighscoreManager::saveHighscore(int score)
{
    int currentHighscore = loadHighscore();

    if (score > currentHighscore)
    {
        record = score;
        nlohmann::json jsonFile;
        jsonFile["highscore"] = score;

        std::ofstream file(_filename);
        if (file)
        {
            file << jsonFile.dump(4);
        }
    }
}
