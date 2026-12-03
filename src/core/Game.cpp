#include "core/Game.hpp"

#include "core/Config.hpp"
#include "states/MenuState.hpp"

#include <algorithm>
#include <utility>

namespace ark
{
Game::Game() : m_view(sf::FloatRect({0.f, 0.f}, {config::Width, config::Height}))
{
    sf::ContextSettings context;
    context.antiAliasingLevel = 8;

    m_window.create(sf::VideoMode({config::WindowWidth, config::WindowHeight}),
                    config::WindowTitle,
                    sf::Style::Default,
                    sf::State::Windowed,
                    context);
    m_window.setVerticalSyncEnabled(true);
    m_window.setKeyRepeatEnabled(false);
    updateView(m_window.getSize());

    m_audio.setVolume(m_settings.soundVolume);
    push(std::make_unique<MenuState>(*this));
    applyChanges();
}

void Game::run()
{
    sf::Clock clock;
    float     accumulator = 0.f;

    while (m_window.isOpen())
    {
        accumulator += std::min(clock.restart().asSeconds(), config::MaxFrameTime);
        processEvents();

        while (accumulator >= config::FixedStep && m_window.isOpen())
        {
            update(config::FixedStep);
            accumulator -= config::FixedStep;
        }

        if (!m_window.isOpen())
            break;
        render(accumulator / config::FixedStep);

        // Fallback frame limit in case the driver ignores vertical sync.
        const sf::Time spent = clock.getElapsedTime();
        if (spent < sf::milliseconds(4))
            sf::sleep(sf::milliseconds(4) - spent);
    }
}

void Game::processEvents()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            quit();
            return;
        }
        if (const auto* resized = event->getIf<sf::Event::Resized>())
            updateView(resized->size);

        if (!m_states.empty())
            m_states.back()->handleEvent(*event);
        applyChanges();

        if (!m_window.isOpen())
            return;
    }
}

void Game::update(float dt)
{
    m_background.update(dt);
    if (!m_states.empty())
        m_states.back()->update(dt);
    applyChanges();
}

void Game::render(float alpha)
{
    if (m_states.empty())
        return;

    m_window.clear(sf::Color::Black);
    m_window.setView(m_view);

    // Find the lowest state that is still visible beneath the overlays.
    std::size_t first = m_states.size() - 1;
    while (first > 0 && m_states[first]->isOverlay())
        --first;

    for (std::size_t i = first; i < m_states.size(); ++i)
    {
        // Covered states are frozen, so they are drawn without interpolation.
        m_states[i]->render(m_window, i + 1 == m_states.size() ? alpha : 1.f);
        m_window.setView(m_view);
    }
    m_window.display();
}

// Keeps the 800x600 picture proportional when the window is resized or maximised.
void Game::updateView(sf::Vector2u size)
{
    if (size.x == 0 || size.y == 0)
        return;

    const float windowRatio = static_cast<float>(size.x) / static_cast<float>(size.y);
    const float gameRatio   = config::Width / config::Height;
    sf::FloatRect viewport({0.f, 0.f}, {1.f, 1.f});

    if (windowRatio > gameRatio)
    {
        viewport.size.x     = gameRatio / windowRatio;
        viewport.position.x = (1.f - viewport.size.x) / 2.f;
    }
    else
    {
        viewport.size.y     = windowRatio / gameRatio;
        viewport.position.y = (1.f - viewport.size.y) / 2.f;
    }
    m_view.setViewport(viewport);
}

void Game::push(std::unique_ptr<State> state)
{
    m_changes.push_back({Action::Push, std::move(state)});
}

void Game::pop()
{
    m_changes.push_back({Action::Pop, nullptr});
}

void Game::replaceAll(std::unique_ptr<State> state)
{
    m_changes.push_back({Action::ReplaceAll, std::move(state)});
}

void Game::quit()
{
    m_window.close();
}

void Game::applyChanges()
{
    for (Change& change : m_changes)
    {
        switch (change.action)
        {
            case Action::Push: m_states.push_back(std::move(change.state)); break;
            case Action::Pop:
                if (!m_states.empty())
                    m_states.pop_back();
                break;
            case Action::ReplaceAll:
                // Destroy overlays before the states they refer to.
                while (!m_states.empty())
                    m_states.pop_back();
                m_states.push_back(std::move(change.state));
                break;
        }
    }
    m_changes.clear();
}

bool Game::submitScore(int score)
{
    if (score <= m_bestScore)
        return false;
    m_bestScore = score;
    return true;
}
} // namespace ark
