#include "raylib.h"  //uhm ._.
#include <stdlib.h> //for random nums
#include <time.h> //for time

int main()
{
    InitWindow(1280, 720, "CSS - Canadian Shuttle Survival");  //oppening game window

    InitAudioDevice(); //for the sounds of explosion and thrust and any additional sound

    //sounds
    Sound beepSound = LoadSound("soundBeep.mp3");
    Sound exhaustSound = LoadSound("ExhuastSound.mp3");
    Sound explosionSound = LoadSound("explostion.mp3");

    //timer starts from 0 but is every three second delay between each
    float beepTimer = 0.0f;
    float beepDelay = 3.0f;

    //setting for full screen game
    int monitor = GetCurrentMonitor();
    int screenWidth = GetMonitorWidth(monitor);
    int screenHeight = GetMonitorHeight(monitor);

    SetWindowSize(screenWidth, screenHeight);
    ToggleFullscreen();

    //adding images
    Texture2D shuttle = LoadTexture("spaceshuttle.png");
    Texture2D flame = LoadTexture("flame2.png");
    Texture2D explosion = LoadTexture("Explosion.png");
    Texture2D asteroid = LoadTexture("Astroid.png");

    SetTargetFPS(60); //setting fps
    srand(time(NULL)); //this makes random numbers to be different each time they come up

    //scales
    float shuttleScale = 0.5f; 
    float flameSize = 60.0f;
    float explosionScale = 0.025f;
    float asteroidScale = 0.125f;

    //since the shuttle was too big we gonna make it small 
    float shuttleWidth = shuttle.width * shuttleScale;
    float shuttleHeight = shuttle.height * shuttleScale;

    int totalSeconds = 3 * 60; //game is 3 mins (8 min initially cuz real shuttle has an 8 min of danger zone)

    //shuttle position
    float shuttleX = (screenWidth - shuttleWidth) /2.0f;
    float shuttleY = (screenHeight - shuttleHeight) / 2.0f;

    float moveSpeed = 4.0f; //speed of shuttle on the screen when you move it

    int altitude = 300; //initial hegiht above ground
    int shuttleSpeed = 28000; //initial velocity

    int gameState = 0; //we will hve welcome page/ explenation page/ start page/ and game page
    float introTimer = 0.0f;
    float gameTimer = 0.0f;


    //reminder: tru whenever theer was an explosion
    bool explosionActive = false; 
    bool explosionDone = false;

    int ePressCount = 0; //for estinguishing the fire
    int ePressNeeded = GetRandomValue(5, 25);  //not all explosions are the same difficukty to control

    float asteroidX = -200.0f; //coming from far left 
    float asteroidY = screenHeight / 2.0f;  //from the middle
    float asteroidSpeed = 8.0f;  //speed (related to the space shuttle)

    bool asteroidTutorial = false; 
    bool asteroidFinished = false;

    //danger stuff
    float badAltitudeTimer = 0.0f;
    float badSpeedTimer = 0.0f;
    bool shuttleOutOfControl = false;
    bool gameOver = false;
    bool playerWon = false;

    float crashDirection = 1.0f;

    int gameOverReason = 0; //for later

    bool tutorialFinished = false;

    int eventType = 0;  //each event gonna have a number
    float nextEventTimer = 0.0f;
    float eventTimer = 0.0f;

    Rectangle startButton = 
    {
        screenWidth / 2.0f - 100,
        screenHeight / 2.0f + 100,
        200,
        60
    };

    while (!WindowShouldClose()) //unitl the gamer didn't close the game
    {
        float deltaTime = GetFrameTime();  //the time spended from last frame (lets say its 0.016 so something around 1/60 seconds)

        beepTimer += deltaTime; //I KEEP THE SPACES CORRECTLY MR SMITH. beep sound is for hype and all

        if (beepTimer >= beepDelay)  //beep delay is 3 secs and as soon as the diff between two frames is more than 3 mins its gonna be like BEEP
        {
            PlaySound(beepSound);
            beepTimer = 0.0f;
        }

        if (gameState == 3 && !gameOver && !playerWon && IsKeyDown(KEY_A)) //basically if the game is not done yet, PLEASE play thrust sound with A
        {
            if (!IsSoundPlaying(exhaustSound))
            {
                PlaySound(exhaustSound);
            }
        }
        else
        {
            StopSound(exhaustSound);
        }

        if (gameState == 0)//first page
        {
            introTimer += deltaTime; //keep adding to timer

            if (introTimer >= 3.0f) //after 3 seconds game state is 1
            {
                gameState = 1;
                introTimer = 0.0f;
            }
        }
        else if (gameState == 1) //same thing as above, just movign between states
        {
            introTimer += deltaTime;

            if (introTimer >= 4.0f)
            {
                gameState = 2;
            }
        }

        if (gameState == 2) //start page
        {
            Vector2 mousePos = GetMousePosition(); //track the mouse

            if (CheckCollisionPointRec(mousePos, startButton) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                gameState = 3; //change the game state
                gameTimer = 0.0f; //reset the timer
            }
        }

        if (gameState == 3)
        {
            if (!gameOver && !playerWon) //till player has not messed up
            {
                gameTimer += deltaTime; //again, adding to the timer

                if (gameTimer >= totalSeconds) //won yay
                {
                    playerWon = true;
                }

                if (IsKeyDown(KEY_W))
                {
                    shuttleY -= moveSpeed;
                    altitude += 1; //shuttle goes up
                }

                if (IsKeyDown(KEY_S))
                {
                    shuttleY += moveSpeed;
                    altitude -= 1; //shuttle goes down
                }

                if (IsKeyDown(KEY_A))
                {
                    shuttleSpeed += 50; //increase in speed
                }

                if (IsKeyDown(KEY_D)) //decrease in your speed
                {
                    shuttleSpeed -= 50;
                }

                if (shuttleY < 0) //making sure the shuttle is not going out of the screen from up
                    shuttleY = 0;

                if (shuttleY > screenHeight - shuttleHeight) //making sure not going down
                    shuttleY = screenHeight - shuttleHeight;

                if (altitude < 0) //ummm if altitude is negative we ALL GONNA DIE
                    altitude = 0;

                if (shuttleSpeed < 0) //yea we don't need negative speed either
                    shuttleSpeed = 0;

                if (altitude < 250 || altitude > 450) //if less than 250 or more than 450
                {
                    badAltitudeTimer += deltaTime; //WE GONNA USE OUR TIMER TO THREATEN THE PLAYER 

                    if (badAltitudeTimer >= 10.0f) // if it took them more than 10 seconds to fix it we gonna have another disaster
                    {
                        shuttleOutOfControl = true;
                        gameOver = true;
                        gameOverReason = 1; //not acceptable height

                        if (altitude < 250)
                            crashDirection = 1.0f; //goes down
                        else
                            crashDirection = -1.0f; //goes up
                    }
                }
                else
                {
                    badAltitudeTimer = 0.0f;
                }

                if (gameTimer > 10.0f)
                {
                    if (shuttleSpeed > 30000) //if more than acceptable range
                    {
                        badSpeedTimer += deltaTime; //TIMER AGAIN BABAY

                        if (badSpeedTimer >= 10.0f) //if took more than 10 sec
                        {
                            gameOver = true; //boo
                            gameOverReason = 2; //high speed
                        }
                    }
                    else if (shuttleSpeed < 26000)
                    {
                        badSpeedTimer += deltaTime;

                        if (badSpeedTimer >= 10.0f)
                        {
                            gameOver = true; //boo
                            gameOverReason = 3;//low speed
                        }
                    }
                    else
                    {
                        badSpeedTimer = 0.0f; //reset timer
                    }
                }

                if (!tutorialFinished && gameTimer > 20.0f && gameTimer <= 30.0f && asteroidFinished == false) //between 20 to 30 sec toutorial for asteroid
                {
                    asteroidTutorial = true;
                    asteroidX += asteroidSpeed; //astroid moves

                    if (asteroidX > screenWidth + 200) //goes out of the screen
                    {
                        asteroidTutorial = false;
                        asteroidFinished = true;
                    }
                }

                if (asteroidTutorial)
                {
                    Rectangle shuttleRect = {           //important, shuttle hit box
                        shuttleX + shuttleWidth * 0.18f,
                        shuttleY + shuttleHeight * 0.25f,
                        shuttleWidth * 0.64f,
                        shuttleHeight * 0.50f
                    };

                    Rectangle asteroidRect = {         //IMPOERTANT, asteroid hit box
                        asteroidX + asteroid.width * asteroidScale * 0.2f,
                        asteroidY + asteroid.height * asteroidScale * 0.2f,
                        asteroid.width * asteroidScale * 0.6f,
                        asteroid.height * asteroidScale * 0.6f
                    };

                    if (CheckCollisionRecs(shuttleRect, asteroidRect)) //if they shared a single pixel
                    {
                        gameOver = true;
                        gameOverReason = 4; //collision
                    }
                }

                if (!tutorialFinished && gameTimer > 30.0f && explosionDone == false) //after 30sec tutorial for explosion
                {
                    if (!explosionActive)
                    {
                        PlaySound(explosionSound);
                    }

                    explosionActive = true;
                }

                if (explosionActive && IsKeyPressed(KEY_E))
                {
                    ePressCount++; //keep  pressing

                    if (ePressCount >= ePressNeeded) //needed was random and when count gets to that its done
                    {
                        explosionActive = false;
                        explosionDone = true;
                        StopSound(explosionSound);

                        if (!tutorialFinished)
                        {
                            tutorialFinished = true;
                            nextEventTimer = 0.0f;
                            eventType = 0;
                        }
                    }
                }






                if (tutorialFinished)
                {
                    if (eventType == 0)  //10 sec timer starts
                    {
                        nextEventTimer += deltaTime;

                        if (nextEventTimer >= 10.0f)
                        {
                            eventType = GetRandomValue(1, 6); //one of the six possible values randomli
                            eventTimer = 0.0f;
                            nextEventTimer = 0.0f;

                            if (eventType == 1)
                            {
                                shuttleSpeed = 32000;  //sudden increase in speed
                            }
                            else if (eventType == 2)
                            {
                                shuttleSpeed = 24000; //sudden decrease in speed
                            }
                            else if (eventType == 3)
                            {
                                altitude = 470; //sudden increase in altitude
                                shuttleY -= 40;
                            }
                            else if (eventType == 4)
                            {
                                altitude = 220; //sudden decrease in altitude
                                shuttleY += 40;
                            }
                            else if (eventType == 5)
                            {
                                asteroidX = -200.0f;
                                asteroidY = GetRandomValue(150, screenHeight - 250);
                            }
                            else if (eventType == 6)
                            {
                                PlaySound(explosionSound);

                                explosionActive = true;
                                ePressCount = 0;
                                ePressNeeded = GetRandomValue(5, 20);
                            }
                        }
                    }
                    else
                    {
                        eventTimer += deltaTime;

                        if (eventType == 1 || eventType == 2) //if the event is with speed
                        {
                            if (shuttleSpeed >= 26000 && shuttleSpeed <= 30000)
                                eventType = 0;  //if player fixed it go back to nromal state
                        }
                        else if (eventType == 3 || eventType == 4) //if event is altitude
                        {
                            if (altitude >= 250 && altitude <= 450)
                                eventType = 0; //if fixed, go back to normal
                        }
                        else if (eventType == 5)
                        {
                            asteroidX += asteroidSpeed;

                            if (asteroidX > screenWidth + 200)
                                eventType = 0;

                            Rectangle shuttleRect = {         //shuttle hit box
                                shuttleX + shuttleWidth * 0.18f,
                                shuttleY + shuttleHeight * 0.25f,
                                shuttleWidth * 0.64f,
                                shuttleHeight * 0.50f
                            };

                            Rectangle asteroidRect = {     //asteroid hitbox
                                asteroidX + asteroid.width * asteroidScale * 0.2f,
                                asteroidY + asteroid.height * asteroidScale * 0.2f,
                                asteroid.width * asteroidScale * 0.6f,
                                asteroid.height * asteroidScale * 0.6f
                            };

                            if (CheckCollisionRecs(shuttleRect, asteroidRect))
                            {
                                gameOver = true;
                                gameOverReason = 4; //collision
                            }
                        }
                        else if (eventType == 6) //explosion
                        {
                            if (!explosionActive)
                            {
                                StopSound(explosionSound);
                                eventType = 0; //if fixed go to normal 
                            }
                        }
                    }
                }
            }

            if (shuttleOutOfControl)
            {
                shuttleY += crashDirection * 12.0f; //crashes if out of control
            }
        }

        BeginDrawing();
        ClearBackground(BLACK); //background 


        //THE GAME SCENARIO
        if (gameState == 0)
        {
            DrawText("Welcome to CSS", screenWidth / 2 - 180, screenHeight / 2 - 60, 50, WHITE);
            DrawText("Canadian Shuttle Survival", screenWidth / 2 - 260, screenHeight / 2, 40, SKYBLUE);
        }
        else if (gameState == 1)
        {
            DrawText("In this game, you must try to save", screenWidth / 2 - 360, screenHeight / 2 - 80, 35, WHITE);
            DrawText("the first Canadian space shuttle", screenWidth / 2 - 340, screenHeight / 2 - 30, 35, WHITE);
            DrawText("from the dangerous conditions of space.", screenWidth / 2 - 390, screenHeight / 2 + 20, 35, SKYBLUE);
        }

        //START PAGE
        else if (gameState == 2)
        {
            DrawText("Are you ready?", screenWidth / 2 - 160, screenHeight / 2 - 80, 45, WHITE);

            Vector2 mousePos = GetMousePosition();

            if (CheckCollisionPointRec(mousePos, startButton))
                DrawRectangleRec(startButton, SKYBLUE);  //hover style, I'm sure you're impressed mr smith
            else
                DrawRectangleRec(startButton, DARKBLUE);

            DrawText("START", startButton.x + 55, startButton.y + 15, 30, WHITE);
        }



        //THE GAME ITSELF
        else if (gameState == 3)
        {
            if (IsKeyDown(KEY_A) && !gameOver && !playerWon) //If you held A and not defeated yet, show flame
            {
                Rectangle flameSource = {
                    0,
                    0,
                    (float)flame.width,
                    (float)flame.height
                };

                Rectangle flameDest = {
                    shuttleX + shuttleWidth * 1.0f,
                    shuttleY + shuttleHeight * 0.55f,
                    flameSize,
                    flameSize
                };

                Vector2 flameOrigin = {
                    flameSize / 2.0f,
                    flameSize / 2.0f
                };

                DrawTexturePro(flame, flameSource, flameDest, flameOrigin, 225.0f, WHITE); //draw texture pro cuz I wanted to rotate the flame
            }

            if (!tutorialFinished && gameTimer > 17.0f && gameTimer <= 20.0f && asteroidFinished == false && !gameOver) //astroid danger alert in tutorial
            {
                DrawTriangle(Vector2{120, asteroidY}, Vector2{40, asteroidY - 40}, Vector2{40, asteroidY + 40}, RED); //the arrow 
                DrawText("ASTEROID INCOMING!", 40, asteroidY - 90, 25, ORANGE);
            }

            if (eventType == 5 && asteroidX < 0 && tutorialFinished && !gameOver)
            {
                DrawTriangle(Vector2{120, asteroidY}, Vector2{40, asteroidY - 40}, Vector2{40, asteroidY + 40}, RED); //astroid danger alert in game
                DrawText("ASTEROID INCOMING!", 40, asteroidY - 90, 25, ORANGE);
            }

            if (asteroidTutorial || eventType == 5) //drawing astroid when needed with normal scale
            {
                DrawTextureEx(asteroid, Vector2{asteroidX, asteroidY}, 0.0f, asteroidScale, WHITE);
            }

            DrawTextureEx(shuttle, Vector2{shuttleX, shuttleY}, 0.0f, shuttleScale, WHITE); //drawing the shuttle

            if (gameOver) //if defeated
            {
                StopSound(exhaustSound); //I had this issue in lsat year project where the sound wouldn't stop
                StopSound(explosionSound);

                DrawText("GAME OVER", screenWidth / 2 - 180, screenHeight / 2 - 80, 60, RED);
                //reasons 
                if (gameOverReason == 1)
                    DrawText("You lost control of the shuttle!", screenWidth / 2 - 270, screenHeight / 2, 30, WHITE);
                else if (gameOverReason == 2)
                    DrawText("The shuttle left orbit!", screenWidth / 2 - 220, screenHeight / 2, 30, WHITE);
                else if (gameOverReason == 3)
                    DrawText("The shuttle crashed!", screenWidth / 2 - 190, screenHeight / 2, 30, WHITE);
                else if (gameOverReason == 4)
                    DrawText("The shuttle was hit by an asteroid!", screenWidth / 2 - 310, screenHeight / 2, 30, WHITE);
            }
            else if (playerWon)
            {
                StopSound(exhaustSound);//smae thing
                StopSound(explosionSound);

                DrawText("YOU SAVED THE SHUTTLE!", screenWidth / 2 - 360, screenHeight / 2 - 60, 45, GREEN);
                DrawText("Mission Complete", screenWidth / 2 - 170, screenHeight / 2, 35, WHITE);
            }
            else if (explosionActive)
            {
                DrawTextureEx(
                    explosion,
                    Vector2{shuttleX + shuttleWidth * 0.72f, shuttleY + shuttleHeight * 0.62f}, //on/relative to the shuttle
                    0.0f,
                    explosionScale,
                    WHITE
                );

                DrawText("Press E to turn off the fire!", screenWidth / 2 - 230, shuttleY - 50, 30, RED);
                DrawText(TextFormat("E pressed: %i", ePressCount), screenWidth / 2 - 100, shuttleY - 15, 25, ORANGE);
            }
            else
            {
                //danger signs
                if (!tutorialFinished)
                {
                    if (gameTimer <= 10.0f)
                        DrawText("Tutorial: Keep altitude between 250 and 450 km", screenWidth / 2 - 390, shuttleY - 50, 30, YELLOW);
                    else if (gameTimer <= 20.0f)
                        DrawText("Tutorial: Keep speed between 26000 and 30000 km/h", screenWidth / 2 - 430, shuttleY - 50, 30, ORANGE);
                    else if (asteroidTutorial)
                        DrawText("Tutorial: Avoid the asteroid!", screenWidth / 2 - 220, shuttleY - 50, 35, RED);
                    else if (explosionDone)
                        DrawText("Tutorial complete!", screenWidth / 2 - 170, shuttleY - 50, 30, GREEN);
                }
                //mission signs
                else
                {
                    if (eventType == 0)
                        DrawText("Mission Mode: Stay alive!", screenWidth / 2 - 190, shuttleY - 50, 30, SKYBLUE);
                    else if (eventType == 1)
                        DrawText("Speed is too high! Slow down!", screenWidth / 2 - 240, shuttleY - 50, 30, RED);
                    else if (eventType == 2)
                        DrawText("Speed is too low! Speed up!", screenWidth / 2 - 230, shuttleY - 50, 30, RED);
                    else if (eventType == 3)
                        DrawText("Altitude is too high! Go down!", screenWidth / 2 - 250, shuttleY - 50, 30, RED);
                    else if (eventType == 4)
                        DrawText("Altitude is too low! Go up!", screenWidth / 2 - 230, shuttleY - 50, 30, RED);
                    else if (eventType == 5)
                        DrawText("Avoid the asteroid!", screenWidth / 2 - 170, shuttleY - 50, 35, RED);
                }
            }

            int timeLeft = totalSeconds - (int)gameTimer;   //game's timer

            if (timeLeft < 0) //no negative time
                timeLeft = 0;

            int minutes = timeLeft / 60;
            int seconds = timeLeft % 60;

            DrawText(TextFormat("%02i:%02i", minutes, seconds), screenWidth / 2 - 60, 20, 40, WHITE); //i had to search it up but it converys sec to min and sec

            DrawText("Altitude", 30, 100, 30, SKYBLUE);

            Color altitudeColor = WHITE;

            if (altitude < 250 || altitude > 450) //if danger range
                altitudeColor = RED;

            DrawText(TextFormat("%i km", altitude), 30, 140, 30, altitudeColor);


            //speed
            DrawText("Speed", 30, 190, 30, SKYBLUE);

            Color speedColor = WHITE;

            if (gameTimer > 10.0f) //َAfter 10 sec out of range of speed danger
            {
                if (shuttleSpeed < 26000 || shuttleSpeed > 30000)
                    speedColor = RED;
            }

            DrawText(TextFormat("%i km/h", shuttleSpeed), 30, 230, 30, speedColor);

            if (!gameOver && !playerWon) //lower left part
            {
                DrawText("W/S = Altitude", 30, screenHeight - 100, 25, LIGHTGRAY);
                DrawText("A/D = Speed", 30, screenHeight - 70, 25, LIGHTGRAY);
                DrawText("E = Turn off fire", 30, screenHeight - 40, 25, LIGHTGRAY);
            }

            if (!gameOver && !playerWon && (altitude < 250 || altitude > 450)) //altitude danger
            {
                DrawText(TextFormat("Altitude Danger: %.1f / 10.0 seconds", badAltitudeTimer), 30, 280, 25, RED);
            }

            if (!gameOver && !playerWon && gameTimer > 10.0f &&
                (shuttleSpeed < 26000 || shuttleSpeed > 30000)) //speed danger
            {
                DrawText(TextFormat("Speed Danger: %.1f / 10.0 seconds", badSpeedTimer), 30, 310, 25, RED);
            }
        }

        EndDrawing();
    }

    //REMOVING pics and sounds
    UnloadTexture(shuttle);
    UnloadTexture(flame);
    UnloadTexture(explosion);
    UnloadTexture(asteroid);
    UnloadSound(beepSound);
    UnloadSound(exhaustSound);
    UnloadSound(explosionSound);
    
    //removing window and audio
    CloseAudioDevice();
    CloseWindow();

    return 0;
}