#include "pch.h"
#include "GameEngine.h"

bool GameEngine::Backtrack(std::vector<double>& cards)
{
    if (cards.size() == 1)
        return std::abs(cards[0] - 24.0) < 1e-6;

    for (size_t i = 0; i < cards.size(); i++)
    {
        for (size_t j = i + 1; j < cards.size(); j++)
        {
            std::vector<double> next;
            for (size_t k = 0; k < cards.size(); k++)
                if (k != i && k != j) next.push_back(cards[k]);

            double a = cards[i], b = cards[j];
            double ops[] = { a + b, a - b, b - a, a * b };

            for (double v : ops) {
                next.push_back(v);
                if (Backtrack(next)) return true;
                next.pop_back();
            }
            if (b != 0) {
                next.push_back(a / b);
                if (Backtrack(next)) return true;
                next.pop_back();
            }
            if (a != 0) {
                next.push_back(b / a);
                if (Backtrack(next)) return true;
                next.pop_back();
            }
        }
    }
    return false;
}

bool GameEngine::JudgePoint24(const std::array<int, 4>& cards)
{
    std::vector<double> v(cards.begin(), cards.end());
    return Backtrack(v);
}

bool GameEngine::FindSolution(std::vector<double>& cards, std::vector<std::wstring>& exprs, std::wstring& result)
{
    if (cards.size() == 1)
    {
        if (std::abs(cards[0] - 24.0) < 1e-6) {
            result = exprs[0];
            return true;
        }
        return false;
    }

    for (size_t i = 0; i < cards.size(); i++)
    {
        for (size_t j = i + 1; j < cards.size(); j++)
        {
            std::vector<double> nextCards;
            std::vector<std::wstring> nextExprs;
            for (size_t k = 0; k < cards.size(); k++) {
                if (k != i && k != j) {
                    nextCards.push_back(cards[k]);
                    nextExprs.push_back(exprs[k]);
                }
            }

            double a = cards[i], b = cards[j];
            auto ea = exprs[i], eb = exprs[j];

            struct { double val; std::wstring expr; } combos[] = {
                { a + b, L"(" + ea + L" + " + eb + L")" },
                { a - b, L"(" + ea + L" - " + eb + L")" },
                { b - a, L"(" + eb + L" - " + ea + L")" },
                { a * b, L"(" + ea + L" \u00D7 " + eb + L")" },
            };

            for (auto& [val, expr] : combos) {
                nextCards.push_back(val);
                nextExprs.push_back(expr);
                if (FindSolution(nextCards, nextExprs, result)) return true;
                nextCards.pop_back();
                nextExprs.pop_back();
            }
            if (b != 0) {
                nextCards.push_back(a / b);
                nextExprs.push_back(L"(" + ea + L" \u00F7 " + eb + L")");
                if (FindSolution(nextCards, nextExprs, result)) return true;
                nextCards.pop_back();
                nextExprs.pop_back();
            }
            if (a != 0) {
                nextCards.push_back(b / a);
                nextExprs.push_back(L"(" + eb + L" \u00F7 " + ea + L")");
                if (FindSolution(nextCards, nextExprs, result)) return true;
                nextCards.pop_back();
                nextExprs.pop_back();
            }
        }
    }
    return false;
}

std::wstring GameEngine::GetSolution(const std::array<int, 4>& cards)
{
    std::vector<double> v(cards.begin(), cards.end());
    std::vector<std::wstring> exprs;
    for (int c : cards) exprs.push_back(std::to_wstring(c));
    std::wstring result;
    if (FindSolution(v, exprs, result))
        return result + L" = 24";
    return L"No solution";
}
