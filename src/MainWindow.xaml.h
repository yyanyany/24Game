#pragma once

#include "MainWindow.g.h"
#include "GameEngine.h"
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <random>

namespace winrt::_24Game::implementation
{
    struct MainWindow : MainWindowT<MainWindow>
    {
        MainWindow()
        {
        }

        void InitWindow();

        int32_t MyProperty();
        void MyProperty(int32_t value);

        void OnDealClick(Windows::Foundation::IInspectable const& sender, Microsoft::UI::Xaml::RoutedEventArgs const& e);
        void OnSolutionClick(Windows::Foundation::IInspectable const& sender, Microsoft::UI::Xaml::RoutedEventArgs const& e);

    private:
        std::array<int, 4> m_cardValues{};       // 1-13
        std::array<int, 4> m_cardSuits{};         // 0-3: ♠♥♦♣
        std::array<Microsoft::UI::Xaml::Controls::Border, 4> m_cards{};
        bool m_faceUp{ false };
        std::mt19937 m_rng{ std::random_device{}() };

        void InitCards();
        void ShowCardFaces();
        Microsoft::UI::Xaml::UIElement MakeCardFace(int value, int suit);
    };
}

namespace winrt::_24Game::factory_implementation
{
    struct MainWindow : MainWindowT<MainWindow, implementation::MainWindow>
    {
    };
}
