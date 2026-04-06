#include "pch.h"
#include <winrt/Microsoft.UI.Windowing.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>
#include <winrt/Microsoft.UI.h>
#include "MainWindow.xaml.h"
#if __has_include("MainWindow.g.cpp")
#include "MainWindow.g.cpp"
#endif

using namespace winrt;
using namespace Microsoft::UI::Xaml;

namespace winrt::_24Game::implementation
{
    void MainWindow::InitWindow()
    {
        auto displayArea = Microsoft::UI::Windowing::DisplayArea::GetFromWindowId(
            this->AppWindow().Id(), Microsoft::UI::Windowing::DisplayAreaFallback::Primary);
        auto workArea = displayArea.WorkArea();

        int32_t screenMin = (std::min)(workArea.Width, workArea.Height);
        int32_t windowWidth = static_cast<int32_t>(screenMin * 0.75);
        int32_t windowHeight = static_cast<int32_t>(screenMin * 0.38);

        auto appWindow = this->AppWindow();
        appWindow.Resize({ windowWidth, windowHeight });

        int32_t x = workArea.X + (workArea.Width - windowWidth) / 2;
        int32_t y = workArea.Y + (workArea.Height - windowHeight) / 2;
        appWindow.Move({ x, y });

        auto presenter = Microsoft::UI::Windowing::OverlappedPresenter::Create();
        presenter.IsResizable(false);
        presenter.IsMaximizable(false);
        presenter.IsMinimizable(true);
        appWindow.SetPresenter(presenter);

        InitCards();
    }

    int32_t MainWindow::MyProperty()
    {
        throw hresult_not_implemented();
    }

    void MainWindow::MyProperty(int32_t /* value */)
    {
        throw hresult_not_implemented();
    }

    void MainWindow::InitCards()
    {
        auto panel = CardPanel();
        for (int i = 0; i < 4; i++)
        {
            Controls::Border card;
            card.Width(120);
            card.Height(168);
            card.Background(nullptr);
            m_cards[i] = card;
            panel.Children().Append(card);
        }
        OnDealClick(nullptr, nullptr);
    }

    UIElement MainWindow::MakeCardFace(int value, int suit)
    {
        static const wchar_t* suitNames[] = { L"spades", L"hearts", L"diamonds", L"clubs" };
        static const wchar_t* valueNames[] = {
            L"ace", L"2", L"3", L"4", L"5", L"6", L"7",
            L"8", L"9", L"10", L"jack", L"queen", L"king"
        };

        std::wstring filename = std::wstring(valueNames[value - 1]) + L"_of_" + suitNames[suit] + L".svg";
        std::wstring uri = L"ms-appx:///Assets/Cards/" + filename;

        Controls::Image img;
        img.Source(Media::Imaging::SvgImageSource(Windows::Foundation::Uri(uri)));
        img.Stretch(Media::Stretch::Uniform);
        return img;
    }

    void MainWindow::ShowCardFaces()
    {
        for (int i = 0; i < 4; i++)
        {
            m_cards[i].Background(nullptr);
            m_cards[i].Child(MakeCardFace(m_cardValues[i], m_cardSuits[i]));
        }
        m_faceUp = true;
    }

    void MainWindow::OnDealClick(Windows::Foundation::IInspectable const&, Microsoft::UI::Xaml::RoutedEventArgs const&)
    {
        std::uniform_int_distribution<int> valueDist(1, 13);
        std::uniform_int_distribution<int> suitDist(0, 3);
        do {
            for (int i = 0; i < 4; i++)
            {
                m_cardValues[i] = valueDist(m_rng);
                m_cardSuits[i] = suitDist(m_rng);
            }
        } while (!GameEngine::JudgePoint24(m_cardValues));
        SolutionText().Text(L"");
        SolutionBorder().Visibility(Visibility::Collapsed);
        ShowCardFaces();
    }

    void MainWindow::OnSolutionClick(Windows::Foundation::IInspectable const&, Microsoft::UI::Xaml::RoutedEventArgs const&)
    {
        if (!m_faceUp) return;
        auto sol = GameEngine::GetSolution(m_cardValues);
        SolutionText().Text(sol);
        SolutionBorder().Visibility(Visibility::Visible);
    }
}
