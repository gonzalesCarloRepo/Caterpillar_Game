#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <time.h>
#include <fstream>

using namespace sf;

int N=30,M=20;
int size=16;
int w = size*N;
int h = size*M;
int obsSizeX = 4, obsSizeY = 4;

int dir,num=4;

struct Snake
{
    int x,y;
}  s[100];

struct Fruit
{
    int x,y;
} f;

struct PowerUp
{
    int x,y;
} p;

struct Wall
{
    int x,y;
} wall[100]; // Added wall structure

struct Obstacle
{
    int x,y;
} obs[4][16]; // Added obstacle structure for 4 obstacles, each with 16 blocks

int lives = 3; // Added lives variable
int score = 0; // Added score variable
int highScore = 0; // Added high score variable
float powerUpTimer = 0; // Added power-up timer
float powerUpLife = 0; // Added power-up life timer
bool powerUpActive = false; // Added power-up active flag

float countdownTimer = 3; // Added countdown timer
bool countdownActive = true; // Added countdown active flag

bool wallMode = false; // Added wall mode flag
bool obstacleMode = false; // Added obstacle mode flag

// Function to check if a position is inside any of the obstacles
bool isInsideObstacle(int x, int y)
{
    for (int k = 0; k < 4; k++)
    {
        for (int i = 0; i < obsSizeX*obsSizeY; i++)
        {
            if (x == obs[k][i].x && y == obs[k][i].y)
            {
                return true; // The position is inside an obstacle
            }
        }
    }
    return false; // The position is not inside any obstacle
}

void Tick(sf::Sound& soundEat, sf::Sound& soundPowerUp)
{
    if (countdownActive) return; // Don't update the game state if the countdown is active

    for (int i=num; i>0; --i)
    {
        s[i].x=s[i-1].x;
        s[i].y=s[i-1].y;
    }

    if (dir==0) s[0].y+=1;
    if (dir==1) s[0].x-=1;
    if (dir==2) s[0].x+=1;
    if (dir==3) s[0].y-=1;
    if (dir==4)
    {
        s[0].x+=1;    // Diagonal up-right
        s[0].y-=1;
    }
    if (dir==5)
    {
        s[0].x-=1;    // Diagonal up-left
        s[0].y-=1;
    }
    if (dir==6)
    {
        s[0].x+=1;    // Diagonal down-right
        s[0].y+=1;
    }
    if (dir==7)
    {
        s[0].x-=1;    // Diagonal down-left
        s[0].y+=1;
    }

    if ((s[0].x==f.x) && (s[0].y==f.y))
    {
        num++;    // Increase score when snake eats a fruit
        f.x=rand()%(N-2)+1;
        f.y=rand()%(M-2)+1;
        score++;
        soundEat.play(); // Play the "eat" sound when the snake eats a fruit

        // Spawn a new fruit
        do
        {
            f.x=rand()%(N-2)+1;
            f.y=rand()%(M-2)+1;
        }
        while (isInsideObstacle(f.x, f.y));   // Repeat until the fruit is not inside any obstacle
    }

    if ((s[0].x==p.x) && (s[0].y==p.y) && powerUpActive)
    {
        p.x=rand()%(N-2)+1;    // Increase lives when snake eats a power-up
        p.y=rand()%(M-2)+1;
        lives++;
        powerUpActive = false;
        soundPowerUp.play(); // Play the "powerUp" sound when the snake eats a power-up
    }

    if (wallMode)
    {
        if (s[0].x>N-1 || s[0].x<1 || s[0].y>M-1 || s[0].y<1)
        {
            lives = 0; // Game over if snake touches the wall
        }
    }
    else
    {
        if (s[0].x>N) s[0].x=0;
        if (s[0].x<0) s[0].x=N;
        if (s[0].y>M) s[0].y=0;
        if (s[0].y<0) s[0].y=M;
    }

    if (obstacleMode)
    {
        // Initialize the obstacles at the center of each quadrant
        // The size of each obstacle is 3x3
        // You can adjust the size by changing the values in the for loops
        for (int k = 0; k < 4; k++)
        {
            for (int i = 0; i < obsSizeX; i++)
            {
                for (int j = 0; j < obsSizeY; j++)
                {
                    if (k == 0)
                    {
                        obs[k][i*obsSizeX+j].x = N/4 - obsSizeX/2 + i;    // Top-left quadrant
                        obs[k][i*obsSizeX+j].y = M/4 - obsSizeY/2 + j;
                    }
                    if (k == 1)
                    {
                        obs[k][i*obsSizeX+j].x = 3*N/4 - obsSizeX/2 + i;    // Top-right quadrant
                        obs[k][i*obsSizeX+j].y = M/4 - obsSizeY/2 + j;
                    }
                    if (k == 2)
                    {
                        obs[k][i*obsSizeX+j].x = N/4 - obsSizeX/2 + i;    // Bottom-left quadrant
                        obs[k][i*obsSizeX+j].y = 3*M/4 - obsSizeY/2 + j;
                    }
                    if (k == 3)
                    {
                        obs[k][i*obsSizeX+j].x = 3*N/4 - obsSizeX/2 + i;    // Bottom-right quadrant
                        obs[k][i*obsSizeX+j].y = 3*M/4 - obsSizeY/2 + j;
                    }
                }
            }
        }
    }

    for (int i=1; i<num; i++)
        if (s[0].x==s[i].x && s[0].y==s[i].y)
        {
            num=i;    // Decrease lives when snake touches itself
            lives--;
        }
}

int main()
{
    srand(time(0));

    RenderWindow window(VideoMode(w, h), "Caterpillar Game!");

    Texture t1,t2,t3,t4,t5,t6,t7; // Added texture for the pause menu background
    t1.loadFromFile("images/grass.jpg");
    t2.loadFromFile("images/leaf.png");
    t3.loadFromFile("images/heart.png"); // Load the power-up image
    t4.loadFromFile("images/wall.jpg"); // Load the wall image
    t5.loadFromFile("images/bg.png"); // Load the background image
    t6.loadFromFile("images/caterpillar.png"); // Load the caterpillar image
    t7.loadFromFile("images/pause_bg.png"); // Load the pause menu background image

    Sprite sprite1(t1);
    Sprite sprite2(t2);
    Sprite sprite3(t3); // Create a sprite for the power-up
    Sprite sprite4(t4); // Create a sprite for the wall
    Sprite sprite5(t5); // Create a sprite for the background
    Sprite sprite6(t6); // Create a sprite for the background
    Sprite sprite7(t7); // Create a sprite for the pause menu background

    // Get the size of the texture
    sf::Vector2u textureSize = t5.getSize();
    sf::Vector2u textureSizePause = t7.getSize();

    // Calculate the scale factors
    float scaleX = (float) w / textureSize.x;
    float scaleY = (float) h / textureSize.y;
    float scaleXPause = (float) w / textureSizePause.x;
    float scaleYPause = (float) h / textureSizePause.y;

    // Set the scale of the sprite
    sprite5.setScale(scaleX, scaleY);
    sprite7.setScale(scaleXPause, scaleYPause);

    // Set the color of the sprite
    int alpha = 255;
    sprite5.setColor(sf::Color(255, 255, 255, alpha));
    sprite7.setColor(sf::Color(255, 255, 255, alpha));

    Clock clock;
    float timer=0, delay=0.1;

    f.x=rand()%(N-2)+1;
    f.y=rand()%(M-2)+1;
    p.x=rand()%(N-2)+1; // Initialize the power-up position within the game area
    p.y=rand()%(M-2)+1; // Initialize the power-up position within the game area

    // Initialize the snake position at the center of the game area
    s[0].x=N/2;
    s[0].y=M/2;

    // Game state
    bool isPlaying = false;
    bool isPaused = false;
    bool isGameOver = false; // Added game over state
    bool isModeMenu = true; // Added mode menu state
    bool isDifficultyMenu = false; // Added difficulty menu state

    // Create a font
    Font font;
    if (!font.loadFromFile("fonts/arial.ttf"))
    {
        // error...
    }

    // Create a text
    Text text;
    Text modeText;
    Text menuText;
    Text diffText;
    Text pauseText;
    Text pauseMenuText;
    Text gameOverText;
    Text highScoreText; // Added text for high score

    text.setFont(font);
    modeText.setFont(font);
    menuText.setFont(font);
    diffText.setFont(font);
    pauseText.setFont(font);
    pauseMenuText.setFont(font);
    gameOverText.setFont(font);
    highScoreText.setFont(font); // Set the font for high score text

    text.setCharacterSize(16); // in pixels
    modeText.setCharacterSize(14);
    menuText.setCharacterSize(10);
    diffText.setCharacterSize(12);
    pauseText.setCharacterSize(24);
    pauseMenuText.setCharacterSize(10);
    gameOverText.setCharacterSize(32);
    highScoreText.setCharacterSize(16); // Set the character size for high score text

    text.setFillColor(sf::Color::Black);
    modeText.setFillColor(sf::Color::Blue);
    menuText.setFillColor(sf::Color::Red);
    diffText.setFillColor(sf::Color::Blue);
    pauseText.setFillColor(sf::Color::Blue);
    pauseMenuText.setFillColor(sf::Color::Red);
    gameOverText.setFillColor(sf::Color::Red);
    highScoreText.setFillColor(sf::Color::Black); // Set the fill color for high score text

    // Create a text for lives
    Text livesText;
    livesText.setFont(font);
    livesText.setCharacterSize(18); // in pixels
    livesText.setFillColor(sf::Color::Red);
    livesText.setPosition(5, -5); // Position at top left corner

    // Create a text for score
    Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(18); // in pixels
    scoreText.setFillColor(sf::Color::Red);
    scoreText.setPosition(w - 75, -5); // Position at top right corner

    // Create a text for countdown
    Text countdownText;
    countdownText.setFont(font);
    countdownText.setCharacterSize(48); // in pixels
    countdownText.setFillColor(sf::Color::Green);
    countdownText.setPosition(w/2, h/2); // Position at center

    // Load sound buffers
    sf::SoundBuffer bufferGamePlayBG, bufferGameMenuBG, bufferEat, bufferPowerUp, bufferDie;

    if (!bufferGamePlayBG.loadFromFile("audios/gamePlayBG.ogg")) return -1;
    if (!bufferGameMenuBG.loadFromFile("audios/gameMenuBG.wav")) return -1;
    if (!bufferEat.loadFromFile("audios/eat.ogg")) return -1;
    if (!bufferPowerUp.loadFromFile("audios/powerUp.wav")) return -1;
    if (!bufferDie.loadFromFile("audios/die.wav")) return -1;

    // Initialize sounds
    sf::Sound soundGamePlayBG, soundGameMenuBG, soundEat, soundPowerUp, soundDie;

    soundGamePlayBG.setBuffer(bufferGamePlayBG);
    soundGameMenuBG.setBuffer(bufferGameMenuBG);
    soundEat.setBuffer(bufferEat);
    soundPowerUp.setBuffer(bufferPowerUp);
    soundDie.setBuffer(bufferDie);

    // Set the bg sound to loop
    soundGamePlayBG.setLoop(true);
    soundGameMenuBG.setLoop(true);

    // Set volume
    float volumeGamePlayBG = 50.0f; // Adjust this value to change the volume of the game play bg sound
    float volumeGameMenuBG = 50.0f; // Adjust this value to change the volume of the game menu bg sound
    float volumeEat = 100.0f; // Adjust this value to change the volume of the eat sound
    float volumePowerUp = 100.0f; // Adjust this value to change the volume of the powerUp sound
    float volumeDie = 100.0f; // Adjust this value to change the volume of the die sound

    soundGamePlayBG.setVolume(volumeGamePlayBG);
    soundGameMenuBG.setVolume(volumeGameMenuBG);
    soundEat.setVolume(volumeEat);
    soundPowerUp.setVolume(volumePowerUp);
    soundDie.setVolume(volumeDie);

    while (window.isOpen())
    {
        float time = clock.getElapsedTime().asSeconds();
        clock.restart();
        timer+=time;
        powerUpTimer+=time; // Increase the power-up timer
        powerUpLife+=time; // Increase the power-up life timer

        if (countdownActive)
        {
            countdownTimer -= time; // Decrease the countdown timer
            if (countdownTimer <= 0)
            {
                countdownActive = false; // End the countdown
                soundGamePlayBG.play(); // Play the "gamePlayBG" sound when the countdown ends
            }
        }

        Event e;
        while (window.pollEvent(e))
        {
            if (e.type == Event::Closed)
                window.close();

            // Pause and resume
            if (e.type == Event::KeyPressed && e.key.code == Keyboard::P && isPlaying && !isGameOver)
            {
                isPaused = !isPaused;
                if (isPaused)
                {
                    soundGamePlayBG.pause(); // Pause the "gamePlayBG" sound when the game is paused
                }
                else
                {
                    soundGamePlayBG.play(); // Resume the "gamePlayBG" sound when the game is resumed
                }
            }

            // Mode menu
            if (isModeMenu && e.type == Event::KeyPressed && e.key.code == Keyboard::N)
            {
                wallMode = false;
                obstacleMode = false;
                isModeMenu = false;
                isDifficultyMenu = true; // Go to difficulty menu after selecting a mode
                soundGameMenuBG.stop(); // Stop the "gameMenuBG" sound when the game starts
                soundGamePlayBG.play(); // Play the "gamePlayBG" sound when the game starts
            }

            // Wall Mode
            if (isModeMenu && e.type == Event::KeyPressed && e.key.code == Keyboard::W)
            {
                wallMode = true;
                obstacleMode = false;
                isModeMenu = false;
                isDifficultyMenu = true; // Go to difficulty menu after selecting a mode
                soundGameMenuBG.stop(); // Stop the "gameMenuBG" sound when the game starts
                soundGamePlayBG.play(); // Play the "gamePlayBG" sound when the game starts
            }

            // Obstacle Mode
            if (isModeMenu && e.type == Event::KeyPressed && e.key.code == Keyboard::O)
            {
                obstacleMode = true;
                wallMode = false;
                isModeMenu = false;
                isDifficultyMenu = true; // Go to difficulty menu after selecting a mode
                soundGameMenuBG.stop(); // Stop the "gameMenuBG" sound when the game starts
                soundGamePlayBG.play(); // Play the "gamePlayBG" sound when the game starts
            }

            // Difficulty menu
            if (isDifficultyMenu && e.type == Event::KeyPressed && e.key.code == Keyboard::Num1)
            {
                delay = 0.2; // Set delay to a higher value for "EASY" difficulty
                isDifficultyMenu = false;
                isPlaying = true;
                countdownTimer = 3; // Reset countdown timer when starting a new game
                countdownActive = true; // Start the countdown
                s[0].x=N/2; // Reset snake position when starting a new game
                s[0].y=M/2; // Reset snake position when starting a new game
                num=2; // Set the size of the snake to 2 boxes
                soundGameMenuBG.stop(); // Stop the "gameMenuBG" sound when the game starts
                soundGamePlayBG.play(); // Play the "gamePlayBG" sound when the game starts
            }

            if (isDifficultyMenu && e.type == Event::KeyPressed && e.key.code == Keyboard::Num2)
            {
                delay = 0.1; // Set delay to the current value for "NORMAL" difficulty
                isDifficultyMenu = false;
                isPlaying = true;
                countdownTimer = 3; // Reset countdown timer when starting a new game
                countdownActive = true; // Start the countdown
                s[0].x=N/2; // Reset snake position when starting a new game
                s[0].y=M/2; // Reset snake position when starting a new game
                num=2; // Set the size of the snake to 2 boxes
                soundGameMenuBG.stop(); // Stop the "gameMenuBG" sound when the game starts
                soundGamePlayBG.play(); // Play the "gamePlayBG" sound when the game starts
            }

            if (isDifficultyMenu && e.type == Event::KeyPressed && e.key.code == Keyboard::Num3)
            {
                delay = 0.035; // Set delay to a lower value for "HARD" difficulty
                isDifficultyMenu = false;
                isPlaying = true;
                countdownTimer = 3; // Reset countdown timer when starting a new game
                countdownActive = true; // Start the countdown
                s[0].x=N/2; // Reset snake position when starting a new game
                s[0].y=M/2; // Reset snake position when starting a new game
                num=2; // Set the size of the snake to 2 boxes
                soundGameMenuBG.stop(); // Stop the "gameMenuBG" sound when the game starts
                soundGamePlayBG.play(); // Play the "gamePlayBG" sound when the game starts
            }

            // If 'M' key is pressed and the game is paused or not in progress, go back to the main menu
            if (e.key.code == Keyboard::M && (isPaused || !isPlaying))
            {
                isPlaying = false;
                isPaused = false;
                isGameOver = false;
                isModeMenu = true;
                lives = 3; // Reset lives when going back to the menu
                score = 0; // Reset score when going back to the menu
                powerUpTimer = 0; // Reset power-up timer when going back to the menu
                powerUpLife = 0; // Reset power-up life timer when going back to the menu
                powerUpActive = false; // Reset power-up active flag when going back to the menu
                countdownTimer = 3; // Reset countdown timer when going back to the menu
                countdownActive = true; // Start the countdown
                s[0].x=N/2; // Reset snake position when going back to the menu
                s[0].y=M/2; // Reset snake position when going back to the menu
                num=2; // Set the size of the snake to 2 boxes
                soundGamePlayBG.stop(); // Stop the "gamePlayBG" sound when going back to the menu
                soundGameMenuBG.play(); // Play the "gameMenuBG" sound when going back to the menu
            }

            // If 'ESC' key is pressed, quit the program
            if (e.key.code == Keyboard::Escape)
            {
                window.close();
            }
        }

        // Game menu
        if (!isPlaying && !isGameOver && isModeMenu)
        {
            if (soundGamePlayBG.getStatus() == sf::Sound::Playing)
                soundGamePlayBG.stop();
            if (soundGameMenuBG.getStatus() != sf::Sound::Playing)
                soundGameMenuBG.play();

            text.setString("\t\tWelcome to Caterpillar Game\n\n");
            modeText.setString("\t\t\t\tPress [N] for No Wall Mode\n\n"
                               "\t\t\t\tPress [W] for Wall Mode\n\n"
                               "\t\t\t\tPress [O] for Obstacle Mode\n\n"); // Added option for Obstacle Mode
            menuText.setString("\n\n\t\t\t\t\t\tPress [P] to pause ingame\n\n"
                               "  \t\t\t\t\t\t\tPress [ESC] to quit");

            text.setPosition(w/2 - text.getGlobalBounds().width/2, h/(2.5) - text.getGlobalBounds().height/2);
            modeText.setPosition(w/2 - text.getGlobalBounds().width/2, h/(2)- text.getGlobalBounds().height/2);
            menuText.setPosition(w/2 - text.getGlobalBounds().width/2, h/(1.4) - text.getGlobalBounds().height/2);
            window.clear();
            window.draw(sprite5); // Draw the background first
            window.draw(text);
            window.draw(modeText);
            window.draw(menuText);
            window.display();
            continue;
        }

        // Difficulty menu
        if (!isPlaying && !isGameOver && isDifficultyMenu)
        {
            if (soundGamePlayBG.getStatus() == sf::Sound::Playing)
                soundGamePlayBG.stop();
            if (soundGameMenuBG.getStatus() != sf::Sound::Playing)
                soundGameMenuBG.play();

            text.setString("\tChoose Difficulty\n\n");
            diffText.setString("\t\tPress [1] for EASY\n\n"
                               "\t\tPress [2] for NORMAL\n\n"
                               "\t\tPress [3] for HARD\n\n");
            menuText.setString("\n\n\n\t\t\t\t\t\tPress [M] to go menu(mode)\n\n"
                               "  \t\t\t\t\t\t\tPress [ESC] to quit");

            text.setPosition(w/2 - text.getGlobalBounds().width/2, h/2.5 - text.getGlobalBounds().height/2);
            diffText.setPosition(w/2 - text.getGlobalBounds().width/2, h/2.0 - text.getGlobalBounds().height/2);
            menuText.setPosition(w/2 - text.getGlobalBounds().width/1.10, h/(1.5) - text.getGlobalBounds().height/2);
            window.clear();
            window.draw(sprite5); // Draw the background first
            window.draw(text);
            window.draw(diffText);
            window.draw(menuText);
            window.display();
            continue;
        }

        // Pause screen
        if (isPaused)
        {
            if (soundGamePlayBG.getStatus() == sf::Sound::Playing)
                soundGamePlayBG.stop();
            if (soundGameMenuBG.getStatus() != sf::Sound::Playing)
               // soundGameMenuBG.play();

            pauseText.setString("Game Paused\n\n");
            pauseMenuText.setString("\n\n\t\tPress [P] to resume\n\n"
                                    "Press [M] to go back to the menu");
            pauseText.setPosition(w/1.3 - text.getGlobalBounds().width/2, h/2.7 - text.getGlobalBounds().height/2);
            pauseMenuText.setPosition(w/1.3 - text.getGlobalBounds().width/2, h/2.2 - text.getGlobalBounds().height/2);
            window.clear();
            window.draw(sprite7); // Draw the pause menu background first
            window.draw(pauseText);
            window.draw(pauseMenuText);
            window.display();
            continue;
        }

        // Game over screen
        if (isGameOver)
        {
            if (soundGamePlayBG.getStatus() == sf::Sound::Playing)
                soundGamePlayBG.stop();
            if (soundGameMenuBG.getStatus() != sf::Sound::Playing)
                soundGameMenuBG.play();
            gameOverText.setString(" Game Over");
            text.setString("\tYour Score is " + std::to_string(score));
            highScoreText.setString("\tHigh Score: " + std::to_string(highScore)); // Display the high score
            gameOverText.setPosition(w/2 - text.getGlobalBounds().width/2, h/2.8 - text.getGlobalBounds().height/2);
            text.setPosition(w/2 - text.getGlobalBounds().width/2, h/2 - text.getGlobalBounds().height/2);
            highScoreText.setPosition(w/2 - highScoreText.getGlobalBounds().width/2, h/1.8 - highScoreText.getGlobalBounds().height/2); // Position the high score text
            window.clear();
            window.draw(sprite5); // Draw the background first
            window.draw(gameOverText);
            window.draw(text);
            window.draw(highScoreText); // Draw the high score text
            window.draw(menuText);
            window.display();

            continue;
        }

        // Check if lives are zero
        if (lives <= 0)
        {
            isPlaying = false;
            isGameOver = true;
            soundDie.play(); // Play the "die" sound when the game is over
            if (score > highScore) // Check if the current score is higher than the high score
            {
                highScore = score; // Update the high score
                std::ofstream outputFile("highScore/highscore.txt"); // Open the high score file
                if (outputFile.is_open())
                {
                    outputFile << highScore; // Write the high score to the file
                    outputFile.close();
                }
            }
            continue;
        }

        if (!isPaused)
        {
            // Changed the key mapping for directions
            if (Keyboard::isKeyPressed(Keyboard::A) && dir!=2) dir=1;   // Left
            if (Keyboard::isKeyPressed(Keyboard::D) && dir!=1) dir=2;   // Right
            if (Keyboard::isKeyPressed(Keyboard::W) && dir!=0) dir=3;   // Up
            if (Keyboard::isKeyPressed(Keyboard::S) && dir!=3) dir=0;   // Down
            if (Keyboard::isKeyPressed(Keyboard::Numpad7) && dir!=6) dir=5; // Diagonal up-left
            if (Keyboard::isKeyPressed(Keyboard::Numpad9) && dir!=7) dir=4; // Diagonal up-right
            if (Keyboard::isKeyPressed(Keyboard::Numpad1) && dir!=4) dir=7; // Diagonal down-left
            if (Keyboard::isKeyPressed(Keyboard::Numpad3) && dir!=5) dir=6; // Diagonal down-right

            if (timer>delay)
            {
                timer=0;
                Tick(soundEat, soundPowerUp);
            }

            // Spawn a power-up every 30 seconds
            if (powerUpTimer > 30)
            {
                powerUpTimer = 0;
                powerUpLife = 0;
                powerUpActive = true;
                p.x=rand()%(N-2)+1;
                p.y=rand()%(M-2)+1;
            }


            // Spawn the power-up
            if (powerUpTimer > 30)
            {
                powerUpTimer = 0;
                powerUpLife = 0;
                powerUpActive = true;
                do
                {
                    p.x=rand()%(N-2)+1;
                    p.y=rand()%(M-2)+1;
                }
                while (isInsideObstacle(p.x, p.y));   // Repeat until the power-up is not inside any obstacle
            }

            // Despawn the power-up after 2 seconds
            if (powerUpLife > 10)
            {
                powerUpLife = 0;
                powerUpActive = false;
            }
        }

        ////// draw  ///////
        window.clear();

        window.draw(sprite5); // Draw the background first

        for (int i=0; i<N; i++)
            for (int j=0; j<M; j++)
            {
                sprite1.setPosition(i*size, j*size);
                window.draw(sprite1);
            }

        for (int i=0; i<num; i++)
        {
            sprite6.setPosition(s[i].x*size, s[i].y*size);
            window.draw(sprite6);
        }

        sprite2.setPosition(f.x*size, f.y*size);
        window.draw(sprite2);

        // Draw power-up
        if (powerUpActive)
        {
            sprite3.setPosition(p.x*size, p.y*size);
            window.draw(sprite3);
        }

        // Draw walls
        if (wallMode)
        {
            for (int i=0; i<N; i++)
            {
                sprite4.setPosition(i*size, 0);
                window.draw(sprite4);
                sprite4.setPosition(i*size, (M-1)*size);
                window.draw(sprite4);
            }

            for (int j=0; j<M; j++)
            {
                sprite4.setPosition(0, j*size);
                window.draw(sprite4);
                sprite4.setPosition((N-1)*size, j*size);
                window.draw(sprite4);
            }
        }

        // Draw obstacles
        if (obstacleMode)
        {
            for (int k = 0; k < 4; k++)
            {
                for (int i = 0; i < obsSizeX*obsSizeY; i++)
                {
                    if (s[0].x == obs[k][i].x && s[0].y == obs[k][i].y)
                    {
                        lives = 0; // Game over if snake touches an obstacle
                    }
                }
            }

            for (int k = 0; k < 4; k++)
            {
                for (int i = 0; i < obsSizeX*obsSizeY; i++)
                {
                    sprite4.setPosition(obs[k][i].x*size, obs[k][i].y*size);
                    window.draw(sprite4);
                }
            }
        }

        // Draw lives
        livesText.setString("Lives: " + std::to_string(lives));
        window.draw(livesText);

        // Draw score
        scoreText.setString("Score: " + std::to_string(score));
        window.draw(scoreText);

        // Draw countdown
        if (countdownActive)
        {
            countdownText.setString("The Game Starts in\n\t\t\t" +  std::to_string((int)countdownTimer + 1));
            countdownText.setPosition(w/2 - countdownText.getGlobalBounds().width/2, h/2 - countdownText.getGlobalBounds().height/2);
            window.draw(countdownText);
        }

        window.display();
    }
    return 0;
}
