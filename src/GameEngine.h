#pragma once

#include <vector>
#include <string>
#include <array>
#include <cmath>

class GameEngine
{
public:
    static bool JudgePoint24(const std::array<int, 4>& cards);
    static std::wstring GetSolution(const std::array<int, 4>& cards);

private:
    static bool Backtrack(std::vector<double>& cards);
    static bool FindSolution(std::vector<double>& cards, std::vector<std::wstring>& exprs, std::wstring& result);
};
