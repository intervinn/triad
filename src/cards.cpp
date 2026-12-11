#include "cards.h"
#include "input.h"
#include "raylib.h"
#include "btxpack.h"

#include <algorithm>

const std::vector<triad::Card> triad::kCardRegistry = {
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_BARESCENT_PNG, 4, 4, 3, 2},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_BLUE_PNG, 6, 7, 2, 9},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_BRS_CNT_RC7_PNG, 8, 7, 5, 4},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_EYE_PNG, 2, 4, 9, 1},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_GREEN_PNG, 3, 5, 7, 1},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_RED_PNG, 9, 6, 9, 8},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_SHOPKEEPER_PNG, 2, 9, 7, 8},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_SLAND_PNG, 9, 7, 8, 6},
    {triad::CardColor::Neutral, BTX_ASSETS_CARDS_YELLOW_PNG, 9, 9, 7, 9}
};

constexpr const char *kDigits[] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};

triad::BoardScreen::BoardScreen(Game& game, Input& input) : m_game(game), m_input(input), m_tweener() {
    m_left.m_isSelectable = true;
    m_right.m_isSelectable = false;
}

void triad::BoardScreen::OnEnter() {
    SetMode(CardGameplayMode::Select);
}

void triad::BoardScreen::Update(float dt) {
    m_tweener.Update(dt);

    if (m_input.IsActionPressed(InputAction::Down)) {
        switch (m_mode) {
            case triad::CardGameplayMode::Select: m_left.Next(); break;
            case triad::CardGameplayMode::Place: m_grid.Down(); break;
            default: break;
        }
    }
    if (m_input.IsActionPressed(InputAction::Up)) {
        switch (m_mode) {
            case triad::CardGameplayMode::Select: m_left.Back(); break;
            case triad::CardGameplayMode::Place: m_grid.Up(); break;
            default: break;
        }
    }
    if (m_input.IsActionPressed(InputAction::Left) && m_mode == CardGameplayMode::Place) {
        m_grid.Left();
    }
    if (m_input.IsActionPressed(InputAction::Right) && m_mode == CardGameplayMode::Place) {
        m_grid.Right();
    }

    if (m_input.IsActionPressed(InputAction::Confirm)) {
        switch (m_mode) {
            case triad::CardGameplayMode::Select:
            SetMode(CardGameplayMode::Place);
            break;

            case triad::CardGameplayMode::Place:
            if (!m_grid.GetSelected().m_isAir) break;
            m_grid.Place(m_left.GetCurrent());
            m_left.Remove();
            m_left.SelectTop();
            SetMode(CardGameplayMode::Select);
            //SetMode(CardGameplayMode::Wait);
            break;

            default:
            break;
        }
    }
}

void triad::BoardScreen::Draw() {
    ClearBackground(GRAY);
    BeginDrawing();
    m_left.Draw(m_game.m_atlas, {20, 10});
    m_right.Draw(m_game.m_atlas, {m_game.m_width - 85.0f, 10});
    m_grid.Draw(m_game.m_atlas, {135, 10});
    EndDrawing();
}

void triad::BoardScreen::SetMode(CardGameplayMode mode) {
    switch (mode) {
        case triad::CardGameplayMode::Place:
        m_grid.m_isSelectable = true;
        m_left.m_isSelectable = false;
        break;

        case triad::CardGameplayMode::Select:
        m_grid.m_isSelectable = false;
        m_left.m_isSelectable = true;
        break;

        case triad::CardGameplayMode::Wait:
        m_grid.m_isSelectable = false;
        m_left.m_isSelectable = false;
        break;
    }
    m_mode = mode;
}

triad::Card::Card() {
    m_isAir = true;
}

triad::Card::Card(CardColor color, Rectangle sprite, int powl, int powr, int powt, int powb)
    : m_color(color), m_sprite(sprite), m_powl(powl), m_powr(powr), m_powt(powt), m_powb(powb) {
    switch (m_color) {
        case triad::CardColor::Blue:
        m_tint = BLUE;
        break;
        case triad::CardColor::Neutral:
        m_tint = WHITE;
        break;
        case triad::CardColor::Red:
        m_tint = RED;
        break;
    }
    m_isAir = false;
}

void triad::Card::Draw(Texture2D atlas, Vector2 position) {
    if (m_isAir) return;
    DrawTexturePro(atlas, m_sprite, {m_position.x + position.x, m_position.y + position.y, m_sprite.width, m_sprite.height}, {0, 0}, 0, m_tint);
    DrawText(kDigits[m_powl], m_position.x+position.x+45.0f, m_position.y+position.y+5.0f, 8, WHITE);
    DrawText(kDigits[m_powr], m_position.x+position.x+55.0f, m_position.y+position.y+5.0f, 8, WHITE);
    DrawText(kDigits[m_powt], m_position.x+position.x+50.0f, m_position.y+position.y+0.0f, 8, WHITE);
    DrawText(kDigits[m_powb], m_position.x+position.x+50.0f, m_position.y+position.y+10.0f, 8, WHITE);
}

triad::CardGrid::CardGrid() {
    
}

void triad::CardGrid::Draw(Texture2D atlas, Vector2 position) {
    DrawTexturePro(atlas, BTX_ASSETS_FRAME_PNG, {position.x, position.y, BTX_ASSETS_FRAME_PNG.width, BTX_ASSETS_FRAME_PNG.height}, {0, 0}, 0, WHITE);
    for (int i = 0; i < m_cards.size(); i++) {
        int r = i / m_rows;
        int c = i % m_rows;

        m_cards[i].Draw(atlas, {position.x + (c * 65) + (4 * (c+1)), position.y + (r * 80) + (3 * (r+1))});
    }

    if (m_isSelectable) {
        int r = m_selected / m_rows;
        int c = m_selected % m_rows;
        DrawRectangleLinesEx({position.x + (c * 65) + (4 * (c+1)), position.y + (r * 80) + (3 * (r+1)), 65, 80}, 5.0f, WHITE);
    }
}

void triad::CardGrid::Right() {
    if (m_cards.empty() || m_rows <= 0) return;
    int cols = static_cast<int>(m_cards.size()) / m_rows;
    int r = m_selected / cols;
    int c = std::clamp((m_selected % cols) + 1, 0, cols - 1);
    m_selected = r * cols + c;
}

void triad::CardGrid::Left() {
    if (m_cards.empty() || m_rows <= 0) return;
    int cols = static_cast<int>(m_cards.size()) / m_rows;
    int r = m_selected / cols;
    int c = std::clamp((m_selected % cols) - 1, 0, cols - 1);
    m_selected = r * cols + c;
}

void triad::CardGrid::Down() {
    if (m_cards.empty() || m_rows <= 0) return;
    int cols = static_cast<int>(m_cards.size()) / m_rows;
    int r = std::clamp((m_selected / cols) + 1, 0, m_rows - 1);
    int c = m_selected % cols;
    m_selected = r * cols + c;
}

void triad::CardGrid::Up() {
    if (m_cards.empty() || m_rows <= 0) return;
    int cols = static_cast<int>(m_cards.size()) / m_rows;
    int r = std::clamp((m_selected / cols) - 1, 0, m_rows - 1);
    int c = m_selected % cols;
    m_selected = r * cols + c;
}

void triad::CardGrid::Place(Card card) {
    m_cards[m_selected] = card;
}

triad::Card triad::CardGrid::GetSelected() {
    return m_cards[m_selected];
}

void triad::CardDeck::SelectTop() {
    for (int i = 0; i < m_cards.size(); i++) {
        if (!m_cards[i].m_isAir) {
            m_current = i;
        }
    }
}

triad::CardDeck::CardDeck() {
    for (int i = 0; i < m_cards.size(); i++) {
        m_cards[i] = kCardRegistry[GetRandomValue(0, kCardRegistry.size()-1)];
    } 
}

triad::Card triad::CardDeck::GetCurrent() {
    return m_cards[m_current];
}

void triad::CardDeck::Next() {
    for (int i = m_current; i < m_cards.size(); i++) {
        if (i != m_current && !m_cards[i].m_isAir) {
            m_current = i;
            return;
        }
    }
}

void triad::CardDeck::Back() {
    for (int i = m_current; i >= 0; i--) {
        if (i != m_current && !m_cards[i].m_isAir) {
            m_current = i;
            return;
        }
    }
}

void triad::CardDeck::Draw(Texture2D atlas, Vector2 position) {
    for (int i = 0; i < m_cards.size(); i++) {
        if (i == m_current && m_isSelectable) continue;
        m_cards[i].Draw(atlas, {position.x, position.y + (i*40.0f)});
    }

    if (m_isSelectable) {
        m_cards[m_current].Draw(atlas, {position.x + 20.0f, position.y + (m_current * 40.0f)});
    }
}

void triad::CardDeck::Remove() {
    m_cards[m_current] = {};
}