#pragma once

#include "game.h"
#include "input.h"
#include <array>
#include <raylib.h>
#include <vector>

namespace triad {
    enum class CardColor {
        Neutral,
        Blue,
        Red
    };

    enum class CardGameplayMode {
        Select,
        Place,
        Wait
    };

    class Enemy {
    public:
        Enemy(Game& game);
        void Update(float dt);
    private:
        Game& m_game;
    };

    class Card {
    public:
        Card();
        Card(CardColor color, Rectangle sprite, int powl, int powr, int powt, int powb);
        Card(const Card& other) = default;
    
        CardColor m_color;
        Rectangle m_sprite;
        Texture2D m_atlas;
        Color m_tint;

        Vector2 m_position = {0, 0};

        int m_powl;
        int m_powr;
        int m_powt;
        int m_powb;

        bool m_isAir;

        void Draw(Texture2D atlas, Vector2 position);
    };

    class CardGrid {
        public:
            CardGrid();
            void Draw(Texture2D atlas, Vector2 position);

            void Left();
            void Right();
            void Up();
            void Down();

            void Place(Card card);
            Card GetSelected();
            bool m_isSelectable;
        private:
            std::array<Card, 9> m_cards = {};
            int m_rows = 3;
            int m_selected = 0;
    };

    class CardDeck {
    public:
        CardDeck();
        Card GetCurrent();
        void Next();
        void Back();
        void Draw();

        void Draw(Texture2D atlas, Vector2 position);
        void Remove();
        void SelectTop();
        bool m_isSelectable;
    private:
        std::array<Card, 5> m_cards = {};
        int m_current = 0;
    };

    class BoardScreen : public triad::Screen {
    public:
        BoardScreen(Game& game, Input& input);
        void OnEnter() override;
        void Update(float dt) override;
        void Draw() override;

        void SetMode(CardGameplayMode mode);

    private:
        Input& m_input;
        Game& m_game;

        CardDeck m_left;
        CardDeck m_right;
        CardGrid m_grid;

        Tweener m_tweener;

        CardGameplayMode m_mode = CardGameplayMode::Select;
    };

    extern const std::vector<Card> kCardRegistry;
}