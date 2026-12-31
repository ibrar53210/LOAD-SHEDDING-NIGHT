
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <optional>
#include <iostream>

using namespace std;


// ORIGINAL GAME DATA AND RULES

const int SUBJECTS = 3;
const int TOPICS = 4;
const int HOURS = 12;
const int WIN_TOPICS = 8;

const int START_ENERGY = 70;
const int START_BATTERY = 40;
const int STUDY_COST = 15;
const int REST_GAIN = 30;
const int GUEST_GAIN = 20;
const int CHARGE_GAIN = 35;
const int DARK_COST = 25;
const int LOW_ENERGY = 20;

const string NAMES[SUBJECTS] = {
    "Math", "Physics", "Programming"
};

struct Player
{
    int energy;
    int battery;
    int learned;
};

int limit(int value)
{
    if (value > 100) return 100;
    if (value < 0) return 0;
    return value;
}

void learnTopic(Player* p, int book[SUBJECTS][TOPICS])
{
    for (int s = 0; s < SUBJECTS; s++)
    {
        for (int t = 0; t < TOPICS; t++)
        {
            if (book[s][t] == 0)
            {
                book[s][t] = 1;
                p->learned++;
                return;
            }
        }
    }
}

bool study(
    Player* p,
    int book[SUBJECTS][TOPICS],
    bool dark,
    string& message)
{
    if (p->learned >= SUBJECTS * TOPICS)
    {
        message = "All topics are already learned!";
        return false;
    }

    if (p->energy <= LOW_ENERGY)
    {
        message = "Too tired! Please rest.";
        return false;
    }

    if (dark && p->battery < DARK_COST)
    {
        message = "Not enough battery during darkness!";
        return false;
    }

    if (dark)
    {
        p->battery -= DARK_COST;
    }

    p->energy = limit(p->energy - STUDY_COST);

    learnTopic(p, book);

    message = "You successfully learned a topic!";
    return true;
}




// GAMEPLAY SCREEN
void showGameScreen(sf::RenderWindow& window, sf::Font& font, sf::Sprite& backgroundSprite)
{
    // DRAW TEXT
    auto drawText = [&](string message, unsigned int size,
        float x, float y, sf::Color color)
        {
            sf::Text text(font, message, size);
            text.setFillColor(color);
            text.setStyle(sf::Text::Bold);
            text.setPosition({ x, y });
            window.draw(text);
        };

    // DRAW PANEL
    auto drawPanel = [&](float x, float y, float w, float h)
        {
            sf::RectangleShape panel({ w, h });
            panel.setPosition({ x, y });
            panel.setFillColor(sf::Color(5, 20, 55, 225));
            panel.setOutlineThickness(2.f);
            panel.setOutlineColor(sf::Color(40, 165, 255));
            window.draw(panel);
        };

    // DRAW PROGRESS BAR
    auto drawBar = [&](float x, float y, float w,
        float progress, sf::Color color)
        {
            if (progress < 0.f) progress = 0.f;
            if (progress > 1.f) progress = 1.f;

            sf::RectangleShape back({ w, 15.f });
            back.setPosition({ x, y });
            back.setFillColor(sf::Color(30, 40, 65));
            window.draw(back);

            sf::RectangleShape fill({ w * progress, 15.f });
            fill.setPosition({ x, y });
            fill.setFillColor(color);
            window.draw(fill);
        };

    // GAMEPLAY BUTTON GLOW
    sf::Clock buttonGlowClock;
    bool buttonGlowActive = false;
    float buttonGlowCenterX = -1.f;

    // DRAW BUTTON
    auto drawButton = [&](string message, float centerX,
        sf::Color color)
        {
            // SOFT BLUE GLOW
            if (buttonGlowActive &&
                buttonGlowCenterX == centerX &&
                buttonGlowClock.getElapsedTime().asSeconds() < 0.28f)
            {
                sf::RectangleShape glow({ 204.f, 69.f });
                glow.setOrigin({ 102.f, 34.5f });
                glow.setPosition({ centerX, 555.f });
                glow.setFillColor(sf::Color::Transparent);
                glow.setOutlineThickness(7.f);
                glow.setOutlineColor(sf::Color(70, 190, 255, 65));
                window.draw(glow);

                sf::RectangleShape innerGlow({ 196.f, 61.f });
                innerGlow.setOrigin({ 98.f, 30.5f });
                innerGlow.setPosition({ centerX, 555.f });
                innerGlow.setFillColor(sf::Color::Transparent);
                innerGlow.setOutlineThickness(4.f);
                innerGlow.setOutlineColor(sf::Color(100, 210, 255, 100));
                window.draw(innerGlow);
            }

            sf::RectangleShape button({ 190.f, 55.f });
            button.setOrigin({ 95.f, 27.5f });
            button.setPosition({ centerX, 555.f });
            button.setFillColor(sf::Color(5, 25, 65));
            button.setOutlineThickness(3.f);
            button.setOutlineColor(sf::Color(30, 175, 255));
            window.draw(button);

            sf::Text label(font, message, 17);
            label.setFillColor(color);
            label.setStyle(sf::Text::Bold);

            sf::FloatRect bounds = label.getLocalBounds();

            label.setOrigin({
                bounds.position.x + bounds.size.x / 2.f,
                bounds.position.y + bounds.size.y / 2.f
                });

            label.setPosition({ centerX, 555.f });
            window.draw(label);
        };

    // BUTTON CLICK DETECTION
    auto clicked = [&](sf::Vector2f pos, float centerX)
        {
            return sf::FloatRect(
                { centerX - 95.f, 527.5f },
                { 190.f, 55.f }
            ).contains(pos);
        };

    // LOAD GAME BACKGROUND
    sf::Texture gameplayTexture;

    if (!gameplayTexture.loadFromFile("assets/gameplay_background.png"))
    {
        cout << "Error: Gameplay background not found!\n";
        return;
    }

    sf::Sprite gameplayBackground(gameplayTexture);

    gameplayBackground.setScale({
        1000.f / gameplayTexture.getSize().x,
        700.f / gameplayTexture.getSize().y
        });

    // GAME STATE
    Player player = { START_ENERGY, START_BATTERY, 0 };

    int book[SUBJECTS][TOPICS] = { 0 };

    int hour = 1;
    int noCharger = 0;

    bool gameFinished = false;
    bool won = false;

    string gameMessage = "Good luck! Study well for your exam!";

    // GAME LOOP
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f pos =
                        window.mapPixelToCoords(mouse->position);

                    // ACTIVATE GAMEPLAY BUTTON GLOW
                    float clickedCenterX = -1.f;

                    if (!gameFinished)
                    {
                        if (hour == 5)
                        {
                            if (player.energy <= LOW_ENERGY)
                            {
                                if (clicked(pos, 500.f))
                                    clickedCenterX = 500.f;
                            }
                            else if (clicked(pos, 375.f))
                                clickedCenterX = 375.f;
                            else if (clicked(pos, 625.f))
                                clickedCenterX = 625.f;
                        }
                        else if (hour <= HOURS)
                        {
                            if (clicked(pos, 175.f))
                                clickedCenterX = 175.f;
                            else if (clicked(pos, 500.f))
                                clickedCenterX = 500.f;
                            else if (clicked(pos, 825.f))
                                clickedCenterX = 825.f;
                        }
                    }

                    if (clickedCenterX != -1.f)
                    {
                        buttonGlowCenterX = clickedCenterX;
                        buttonGlowClock.restart();
                        buttonGlowActive = true;
                    }

                    // RESTART AND HOME BUTTONS
                    if (gameFinished)
                    {
                        // RESTART
                        if (clicked(pos, 375.f))
                        {
                            player = { START_ENERGY, START_BATTERY, 0 };

                            for (int s = 0; s < SUBJECTS; s++)
                            {
                                for (int t = 0; t < TOPICS; t++)
                                {
                                    book[s][t] = 0;
                                }
                            }

                            hour = 1;
                            noCharger = 0;
                            gameFinished = false;
                            won = false;

                            gameMessage = "Good luck! Study well for your exam!";
                        }
                        // HOME
                        else if (clicked(pos, 625.f))
                        {
                            return;
                        }

                        continue;
                    }

                    bool actionCompleted = false;

                    // HOUR 5: GUEST EVENT
                    if (hour == 5)
                    {
                        if (player.energy <= LOW_ENERGY)
                        {
                            // ONLY SIT WITH GUESTS
                            if (clicked(pos, 500.f))
                            {
                                player.energy = limit(
                                    player.energy + GUEST_GAIN
                                );

                                gameMessage = "You sat with the guests!";
                                actionCompleted = true;
                            }
                        }
                        else
                        {
                            // SIT WITH GUESTS
                            if (clicked(pos, 375.f))
                            {
                                player.energy = limit(
                                    player.energy + GUEST_GAIN
                                );

                                gameMessage = "You sat with the guests!";
                                actionCompleted = true;
                            }

                            // CONTINUE STUDYING
                            else if (clicked(pos, 625.f))
                            {
                                bool isDark = (hour % 3 == 0);

                                actionCompleted = study(
                                    &player, book, isDark, gameMessage
                                );

                                if (actionCompleted)
                                {
                                    noCharger = 3;
                                }
                            }
                        }
                    }

                    // NORMAL HOURS
                    else if (hour <= HOURS)
                    {
                        // STUDY
                        if (clicked(pos, 175.f))
                        {
                            bool isDark = (hour % 3 == 0);

                            actionCompleted = study(
                                &player, book, isDark, gameMessage
                            );
                        }

                        // REST
                        else if (clicked(pos, 500.f))
                        {
                            player.energy = limit(
                                player.energy + REST_GAIN
                            );

                            gameMessage = "You restored your energy!";
                            actionCompleted = true;
                        }

                        // CHARGE PHONE
                        else if (clicked(pos, 825.f))
                        {
                            bool isDark = (hour % 3 == 0);

                            if (isDark || noCharger > 0)
                            {
                                gameMessage = "Charging is unavailable!";
                            }
                            else
                            {
                                player.battery = limit(
                                    player.battery + CHARGE_GAIN
                                );

                                gameMessage = "Battery charged!";
                                actionCompleted = true;
                            }
                        }
                    }

                    // NEXT HOUR
                    if (actionCompleted)
                    {
                        hour++;

                        if (noCharger > 0)
                        {
                            noCharger--;
                        }

                        if (player.learned >= WIN_TOPICS)
                        {
                            gameFinished = true;
                            won = true;
                            gameMessage = "Congratulations! You won!";
                        }
                        else if (hour > HOURS)
                        {
                            gameFinished = true;
                            won = false;
                            gameMessage = "Time is up!";
                        }
                    }
                }
            }
        }

        // DRAW BACKGROUND
        window.clear();
        window.draw(gameplayBackground);

        // GAME TITLE
        // GAME TITLE - BOLD WITH DARK GREEN OUTLINE
        sf::Text gameTitle(font, "LOAD SHEDDING NIGHT", 34);

        gameTitle.setFillColor(sf::Color(130, 255, 130));
        gameTitle.setStyle(sf::Text::Bold);

        gameTitle.setOutlineThickness(2.f);
        gameTitle.setOutlineColor(sf::Color(0, 90, 0));

        gameTitle.setPosition({ 30.f, 20.f });

        window.draw(gameTitle);

        // HOUR PANEL
        drawPanel(745.f, 20.f, 225.f, 65.f);

        drawText("HOUR: " + to_string(hour) + " / 12",
            23, 765.f, 35.f, sf::Color::White);

        // ENERGY PANEL
        drawPanel(30.f, 105.f, 270.f, 105.f);

        drawText("ENERGY", 23,
            50.f, 115.f, sf::Color(255, 220, 50));

        drawText(to_string(player.energy) + " / 100",
            21, 205.f, 115.f, sf::Color::White);

        drawBar(50.f, 165.f, 220.f,
            player.energy / 100.f,
            sf::Color(255, 195, 35));

        // BATTERY PANEL
        drawPanel(700.f, 105.f, 270.f, 105.f);

        drawText("BATTERY", 23,
            720.f, 115.f, sf::Color(40, 220, 255));

        drawText(to_string(player.battery) + " / 100",
            21, 855.f, 115.f, sf::Color::White);

        drawBar(720.f, 165.f, 220.f,
            player.battery / 100.f,
            sf::Color(30, 200, 255));


        // ELECTRICITY INDICATOR
        bool isDark = (hour % 3 == 0);

        sf::Text electricityText(
            font,
            isDark ? "ELECTRICITY: OFF" : "ELECTRICITY: ON",
            23
        );

        electricityText.setStyle(sf::Text::Bold);

        if (isDark)
        {
            // ELECTRICITY OFF - RED WITH BLACK OUTLINE
            electricityText.setFillColor(sf::Color::Red);
            electricityText.setOutlineThickness(1.5f);
            electricityText.setOutlineColor(sf::Color::Black);
        }
        else
        {
            // ELECTRICITY ON - LIGHT GREEN WITH DARK GREEN OUTLINE
            electricityText.setFillColor(sf::Color(100, 255, 100));
            electricityText.setOutlineThickness(1.5f);
            electricityText.setOutlineColor(sf::Color(0, 90, 0));
        }

        electricityText.setPosition({ 35.f, 230.f });

        window.draw(electricityText);


        // SUBJECT TOPIC COUNTS
        int mathTopics = 0;
        int physicsTopics = 0;
        int programmingTopics = 0;

        for (int t = 0; t < TOPICS; t++)
        {
            mathTopics += book[0][t];
            physicsTopics += book[1][t];
            programmingTopics += book[2][t];
        }

        // SUBJECT PANEL FUNCTION
        auto drawSubject = [&](string name, int subjectIndex,
            int learned, float x, sf::Color color)
            {
                drawPanel(x, 325.f, 300.f, 175.f);

                sf::Text subjectTitle(font, name, 25);
                subjectTitle.setFillColor(color);
                subjectTitle.setStyle(sf::Text::Bold);

                sf::FloatRect titleBounds = subjectTitle.getLocalBounds();

                subjectTitle.setOrigin({
                    titleBounds.position.x + titleBounds.size.x / 2.f,
                    titleBounds.position.y + titleBounds.size.y / 2.f
                    });

                subjectTitle.setPosition({ x + 150.f, 352.f });

                window.draw(subjectTitle);

                drawText(to_string(learned) + " / 4 TOPICS",
                    19, x + 95.f, 385.f, sf::Color::White);

                // FOUR NUMBERED TOPIC TILES
                for (int t = 0; t < TOPICS; t++)
                {
                    float tileX = x + 35.f + t * 60.f;

                    sf::RectangleShape tile({ 42.f, 40.f });
                    tile.setPosition({ tileX, 435.f });

                    if (book[subjectIndex][t] == 1)
                    {
                        tile.setFillColor(sf::Color(20, 140, 75));
                    }
                    else
                    {
                        tile.setFillColor(sf::Color(25, 105, 185));
                    }

                    tile.setOutlineThickness(2.f);
                    tile.setOutlineColor(sf::Color(100, 210, 255));
                    window.draw(tile);

                    drawText(to_string(t + 1), 20,
                        tileX + 14.f, 440.f, sf::Color::White);
                }
            };

        // DRAW THREE SUBJECTS
        drawSubject("MATH", 0, mathTopics,
            25.f, sf::Color(255, 220, 70));

        drawSubject("PHYSICS", 1, physicsTopics,
            350.f, sf::Color(100, 210, 255));

        drawSubject("PROGRAMMING", 2, programmingTopics,
            675.f, sf::Color(130, 255, 150));

        // TOTAL TOPICS COUNTER
        drawPanel(730.f, 230.f, 240.f, 55.f);

        drawText(
            "TOPICS: " + to_string(player.learned) + " / 8",
            20,
            755.f,
            245.f,
            sf::Color(255, 220, 70)
        );

        // ACTION BUTTONS
        if (!gameFinished && hour <= HOURS)
        {
            if (hour == 5)
            {
                if (player.energy <= LOW_ENERGY)
                {
                    drawButton(
                        "SIT WITH GUESTS",
                        500.f,
                        sf::Color(100, 230, 255)
                    );
                }
                else
                {
                    drawButton(
                        "SIT WITH GUESTS",
                        375.f,
                        sf::Color(100, 230, 255)
                    );

                    drawButton(
                        "CONTINUE STUDYING",
                        625.f,
                        sf::Color(120, 255, 140)
                    );
                }
            }
            else
            {
                drawButton(
                    "STUDY",
                    175.f,
                    sf::Color::White
                );

                drawButton(
                    "REST",
                    500.f,
                    sf::Color::White
                );

                drawButton(
                    "CHARGE PHONE",
                    825.f,
                    sf::Color::White
                );
            }
        }

        // MESSAGE PANEL
        drawPanel(105.f, 615.f, 790.f, 60.f);

        sf::Text messageText(font, gameMessage, 19);

        messageText.setFillColor(sf::Color::White);
        messageText.setStyle(sf::Text::Bold);

        sf::FloatRect messageBounds = messageText.getLocalBounds();

        messageText.setOrigin({
            messageBounds.position.x + messageBounds.size.x / 2.f,
            messageBounds.position.y + messageBounds.size.y / 2.f
            });

        messageText.setPosition({ 500.f, 645.f });

        window.draw(messageText);

        // GAME RESULT
        if (gameFinished)
        {
            drawPanel(250.f, 250.f, 500.f, 250.f);

            if (won)
            {
                drawText("YOU WON!", 38,
                    405.f, 350.f, sf::Color(100, 255, 120));
            }
            else
            {
                drawText("GAME OVER!", 38,
                    385.f, 275.f, sf::Color::Red);
            }

            // CENTERED TOPICS LEARNED TEXT
            sf::Text topicsText(
                font,
                "TOPICS LEARNED: " + to_string(player.learned),
                23
            );

            topicsText.setFillColor(sf::Color::White);
            topicsText.setStyle(sf::Text::Bold);

            sf::FloatRect topicsBounds = topicsText.getLocalBounds();

            topicsText.setOrigin({
                topicsBounds.position.x + topicsBounds.size.x / 2.f,
                topicsBounds.position.y + topicsBounds.size.y / 2.f
                });

            topicsText.setPosition({ 500.f, 420.f });

            window.draw(topicsText);

            // RESTART BUTTON
            drawButton("RESTART", 375.f, sf::Color(100, 255, 120));

            // HOME BUTTON
            drawButton("HOME", 625.f, sf::Color(100, 220, 255));
        }

        window.display();
    }
}



// HELP SCREEN
void showHelpScreen(sf::RenderWindow& window, sf::Font& font,
    sf::Sprite& backgroundSprite)
{
    // BACK BUTTON
    sf::RectangleShape backButton({ 200.f, 55.f });
    backButton.setOrigin({ 100.f, 27.5f });
    backButton.setPosition({ 500.f, 620.f });
    backButton.setFillColor(sf::Color(5, 25, 65));
    backButton.setOutlineThickness(3.f);
    backButton.setOutlineColor(sf::Color(40, 165, 255));

    sf::Text backText(font, "BACK TO MENU", 20);
    backText.setFillColor(sf::Color::White);
    backText.setStyle(sf::Text::Bold);

    sf::FloatRect backBounds = backText.getLocalBounds();
    backText.setOrigin({
        backBounds.position.x + backBounds.size.x / 2.f,
        backBounds.position.y + backBounds.size.y / 2.f
        });
    backText.setPosition({ 500.f, 620.f });

    // HELP PANEL
    sf::RectangleShape panel({ 850.f, 510.f });
    panel.setPosition({ 75.f, 75.f });
    panel.setFillColor(sf::Color(5, 20, 55, 235));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(sf::Color(40, 165, 255));

    // TITLE
    sf::Text title(font, "HOW TO PLAY", 38);
    title.setFillColor(sf::Color(100, 220, 255));
    title.setStyle(sf::Text::Bold);

    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({
        titleBounds.position.x + titleBounds.size.x / 2.f,
        titleBounds.position.y + titleBounds.size.y / 2.f
        });
    title.setPosition({ 500.f, 115.f });

    // INSTRUCTIONS
    vector<string> instructions = {
        "OBJECTIVE: Learn 8 topics within 12 hours.",
        "STUDY: Learn one topic by spending 15 energy.",
        "REST: Restore 30 energy.",
        "CHARGE PHONE: Gain 35 battery when electricity is ON.",
        "ELECTRICITY: Goes OFF every third hour.",
        "DARKNESS: Studying in darkness uses 25 battery.",
        "GUEST EVENT: In Hour 5, sit with guests to gain 20 energy,",
        "or choose to continue studying.",
        "WIN: Learn at least 8 topics before time runs out."
    };

    vector<float> positions = {
        175.f, 220.f, 265.f, 310.f, 355.f,
        400.f, 445.f, 480.f, 525.f
    };

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    sf::Vector2f pos =
                        window.mapPixelToCoords(mouse->position);



                    

                    if (sf::FloatRect(
                        { 400.f, 592.5f },
                        { 200.f, 55.f }
                    ).contains(pos))
                    {
                        return;
                    }
                }
            }
        }

        window.clear();
        window.draw(backgroundSprite);
        window.draw(panel);
        window.draw(title);

        for (int i = 0; i < instructions.size(); i++)
        {
            sf::Text line(font, instructions[i], 19);
            line.setFillColor(sf::Color::White);
            line.setStyle(sf::Text::Bold);
            line.setPosition({ 120.f, positions[i] });
            window.draw(line);
        }

        window.draw(backButton);
        window.draw(backText);

        window.display();
    }
}



int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 1000, 700 }),
        "LOAD SHEDDING NIGHT"
    );

    window.setFramerateLimit(60);

    // Load background image
    sf::Texture backgroundTexture;

    if (!backgroundTexture.loadFromFile("assets/background.png"))
    {
        cout << "Background image could not be loaded!";
        return 1;
    }

    sf::Sprite backgroundSprite(backgroundTexture);

    // Scale background to cover the window
    sf::Vector2u imageSize = backgroundTexture.getSize();

    float scaleX = 1000.f / imageSize.x;
    float scaleY = 700.f / imageSize.y;

    float scale = max(scaleX, scaleY);

    backgroundSprite.setScale({ scale, scale });

    backgroundSprite.setPosition({
        (1000.f - imageSize.x * scale) / 2.f,
        (700.f - imageSize.y * scale) / 2.f
        });

    // Load font
    sf::Font font;

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        cout << "Font could not be loaded!";
        return 1;
    }

    // Game title
   // LOAD SHEDDING NIGHT TITLE

  // GAME TITLE LOGO
    sf::Texture titleTexture;

    if (!titleTexture.loadFromFile("assets/game_title.png"))
    {
        cout << "Error: Could not load game_title.png\n";
    }

    sf::Sprite titleSprite(titleTexture);

    // Center the logo
    sf::FloatRect titleBounds = titleSprite.getLocalBounds();

    titleSprite.setOrigin({
        titleBounds.position.x + titleBounds.size.x / 2.f,
        titleBounds.position.y + titleBounds.size.y / 2.f
        });

    // Logo size and position
    float logoScale = 540.f / titleBounds.size.x;

    titleSprite.setScale({ logoScale, logoScale });
    titleSprite.setPosition({ 500.f, 160.f });

    // Menu buttons
    // Menu buttons

    // Button glow effects
    sf::RectangleShape buttonGlow[3];

    sf::RectangleShape buttons[3];

   

    sf::Text labels[3] = {
        sf::Text(font, "START GAME", 28),
        sf::Text(font, "HELP", 28),
        sf::Text(font, "EXIT", 28)
    };

    for (int i = 0; i < 3; i++)
    {
        buttons[i].setSize({ 300.f, 65.f });
        buttons[i].setOrigin({ 150.f, 32.5f });

        buttons[i].setPosition({ 500.f, 362.5f + i * 90.f });

        // Glow shape settings
        buttonGlow[i].setSize({ 330.f, 95.f });

        buttonGlow[i].setOrigin({ 165.f, 47.5f });

        buttonGlow[i].setPosition({
            500.f, 362.5f + i * 90.f
            });

        buttonGlow[i].setFillColor(
            sf::Color(80, 200, 255, 0)
        );

        // Midnight Blue button
        buttons[i].setFillColor(sf::Color(15, 35, 65));

        // Ice Blue border
        buttons[i].setOutlineThickness(2.5f);
        buttons[i].setOutlineColor(sf::Color(100, 210, 255));

        // White button text
        labels[i].setFillColor(sf::Color::White);
        labels[i].setStyle(sf::Text::Bold);

        sf::FloatRect bounds = labels[i].getLocalBounds();

        labels[i].setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
            });

        labels[i].setPosition({
            500.f, 362.f + i * 90.f
            });
    }

    // Button animation settings
    float buttonScale[3] = { 1.f, 1.f, 1.f };

    // Button click animation settings
    float clickScale[3] = { 1.f, 1.f, 1.f };

    // Button Click Sound
    sf::SoundBuffer clickBuffer;

    if (!clickBuffer.loadFromFile("assets/menu_click.wav"))
    {
        cout << "Error: Could not load menu_click.wav\n";
    }

    sf::Sound clickSound(clickBuffer);
    // Background Music
    sf::Music backgroundMusic;

    if (!backgroundMusic.openFromFile("assets/music 2.mp3"))
    {
        cout << "Error: Could not load background music\n";
    }
    else
    {
        backgroundMusic.setLooping(true);
        backgroundMusic.setVolume(100.f);
        backgroundMusic.play();
    }

    // Button Hover Sound
    sf::SoundBuffer hoverBuffer;

    if (!hoverBuffer.loadFromFile("assets/menu_hover.wav"))
    {
        cout << "Error: Could not load menu_hover.wav\n";
    }

    sf::Sound hoverSound(hoverBuffer);

    // Track button hover state
    bool isHovering[3] = { false, false, false };

    

    
    

    // Main loop
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                    
                {
                    
                    

                    sf::Vector2f mousePosition =
                        window.mapPixelToCoords(mouse->position);

                    for (int i = 0; i < 3; i++)
                    {
                        if (buttons[i].getGlobalBounds()
                            .contains(mousePosition))
                        {
                            // Trigger button click animation
                            clickScale[i] = 0.90f;

                            clickSound.play();

                            if (i == 0)
                            {
                                showGameScreen(window, font, backgroundSprite);
                            }

                            else if (i == 1)
                                showHelpScreen(window, font, backgroundSprite);

                            else if (i == 2)
                                window.close();
                        }
                    }
                }
            }
        }

        
      
       // Smooth Mouse Hover Animation

        sf::Vector2i mousePixel =
            sf::Mouse::getPosition(window);

        sf::Vector2f mousePosition =
            window.mapPixelToCoords(mousePixel);

        for (int i = 0; i < 3; i++)
        {
            float targetScale = 1.0f;

            if (buttons[i].getGlobalBounds().contains(mousePosition))
            {     

                if (!isHovering[i])
                {
                    hoverSound.play();
                    isHovering[i] = true;
                }

                // Activate Ice Blue Glow
                buttonGlow[i].setFillColor(
                    sf::Color(80, 200, 255, 35)
                );

                buttonGlow[i].setOutlineThickness(8.f);

                buttonGlow[i].setOutlineColor(
                    sf::Color(80, 200, 255, 120)
                );
                targetScale = 1.05f;

                buttons[i].setFillColor(sf::Color(45, 120, 180));
                buttons[i].setOutlineColor(sf::Color(180, 240, 255));
            }
            else
            {
                isHovering[i] = false;

                // Turn off Glow
                buttonGlow[i].setFillColor(
                    sf::Color(80, 200, 255, 0)
                );

                buttonGlow[i].setOutlineThickness(0.f);
                buttons[i].setFillColor(sf::Color(15, 35, 65));
                buttons[i].setOutlineColor(sf::Color(100, 210, 255));
            }

            // Smooth hover animation
            buttonScale[i] +=
                (targetScale - buttonScale[i]) * 0.15f;

            // Smooth click recovery
            clickScale[i] +=
                (1.0f - clickScale[i]) * 0.20f;

            // Combine hover and click animations
            float finalScale = buttonScale[i] * clickScale[i];

            // Apply animation
            buttons[i].setScale({ finalScale, finalScale });
            labels[i].setScale({ finalScale, finalScale });
        }

        // Draw everything
        window.clear();

        window.draw(backgroundSprite);
        window.draw(titleSprite);

        for (int i = 0; i < 3; i++)
        {
            // Draw glow behind the button
            window.draw(buttonGlow[i]);

            // Draw button and text
            window.draw(buttons[i]);
            window.draw(labels[i]);
        }

        window.display();
    }

    return 0;
}
