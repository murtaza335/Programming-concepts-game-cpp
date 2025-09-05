//Include the SFML library for graphics
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>

using namespace sf;
using namespace std;

// Class declaration for managing the application
class Application {
private:
    RenderWindow mainWindow; // Main application window
    Font font;               // Font used for text
    Texture backgroundTexture; // Texture for the background image
    Sprite backgroundSprite;   // Sprite to display the background

    // Buttons and their text
    RectangleShape button1, button2, button3;
    Text text1, text2, text3;

public:
    // Constructor for initializing the main window
    Application(): mainWindow(VideoMode(1920, 1080), "Main Screen"),
        button1(Vector2f(500, 100)),
        button2(Vector2f(500, 100)),
        button3(Vector2f(500, 100)) {}

    // Function to load assets like font and background for the mainwindow
    bool loadAssets() {
        // this functions tries to load assets (font,background texture)
        // Load the font
        if (!font.loadFromFile("arial.ttf")) {
            cerr << "Error loading font!" << endl;
            return false;
        }

        // Load the background texture
        if (!backgroundTexture.loadFromFile("assets\\images\\main_game_bg.png")) {
            cerr << "Error loading background image!" << endl;
            return false;
        }

        // Set the texture to the sprite and scale it to fit the window
        backgroundSprite.setTexture(backgroundTexture);
        float scaleX = static_cast<float>(mainWindow.getSize().x) / backgroundTexture.getSize().x;
        float scaleY = static_cast<float>(mainWindow.getSize().y) / backgroundTexture.getSize().y;
        backgroundSprite.setScale(scaleX, scaleY);

        return true;
    }

    // Function to set up the buttons and their text
    void setupUImainWindow() {
        // Set button positions
        button1.setPosition(1100, 350);
        button2.setPosition(1100, 500);
        button3.setPosition(1100, 650);

        // Set button colors
        button1.setFillColor(Color::Blue);
        button2.setFillColor(Color::Green);
        button3.setFillColor(Color::Red);

        // Set up text for Button 1
        text1.setFont(font);
        text1.setString("VARIABLES");
        text1.setCharacterSize(36);
        text1.setFillColor(Color::White);
        centerText(button1, text1);

        // Set up text for Button 2
        text2.setFont(font);
        text2.setString("LOOPS");
        text2.setCharacterSize(36);
        text2.setFillColor(Color::White);
        centerText(button2, text2);

        // Set up text for Button 3
        text3.setFont(font);
        text3.setString("CONDITIONS");
        text3.setCharacterSize(36);
        text3.setFillColor(Color::White);
        centerText(button3, text3);
    }

    // Function to center the text inside a button
    void centerText(const RectangleShape& button, Text& text) {
        FloatRect buttonBounds = button.getGlobalBounds();
        FloatRect textBounds = text.getLocalBounds();
        text.setPosition(
            buttonBounds.left + (buttonBounds.width - textBounds.width) / 2,
            buttonBounds.top + (buttonBounds.height - textBounds.height) / 2 - 5 // Adjust for baseline
        );
    }

    // Main application loop
    void run() {
        while (mainWindow.isOpen()) {
            handleEvents();
            draw();
        }
    }
    // function for the loading bar 
    int load_bar()
    {// creating the window for the loading bar
        RenderWindow window(VideoMode(1920, 1080), "Loading Resources...");

        // Loading the background image
        Texture load_bg;
        if (!load_bg.loadFromFile("assets\\images\\load_bg.png")) {
            return -1; // Exit if the background image fails to load
        }
        Sprite background(load_bg);

        // Creating the loading bar outline
        RectangleShape loadingBarOutline(Vector2f(600, 50));
        loadingBarOutline.setPosition(660, 515);
        loadingBarOutline.setFillColor(Color::Transparent);
        loadingBarOutline.setOutlineThickness(2);
        loadingBarOutline.setOutlineColor(Color::White);

        // Creating the loading bar fill
        RectangleShape loadingBarFill(sf::Vector2f(0, 50));
        loadingBarFill.setPosition(660, 515);// same position as of the outline of the rectangle
        loadingBarFill.setFillColor(Color::Green);

        // Creating the progress text
        Font font;
        if (!font.loadFromFile("arial.ttf")) {
            return -1; // Exits if the font fails to load
        }
        Text progressText("Loading: 0%", font, 30);
        progressText.setFillColor(Color::White);
        progressText.setPosition(900, 450);

        // using the clock class for managing the time of load bar to take only 3 secs
        Clock clock; // an object of class clock
        float duration = 3.0f; // 3 seconds
        int progress = 0;

        // main loop for the loading bar window
        while (window.isOpen()) {
            Event event;
            // responding to when the 'x' is clicked
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed)
                    window.close();
            }

            // Update progress based on time
            float elapsedTime = clock.getElapsedTime().asSeconds();
            if (elapsedTime <= duration) {
                progress = static_cast<int>((elapsedTime / duration) * 100);
                loadingBarFill.setSize(Vector2f(progress * 6, 50)); // 600px max width
                progressText.setString("Loading: " + to_string(progress) + "%");
            }
            else {
                progress = 100;
                progressText.setString("Loading: 100%");
            }

            // Rendering everything to the screen
            window.clear();
            window.draw(background);
            window.draw(loadingBarOutline);
            window.draw(loadingBarFill);
            window.draw(progressText);
            window.display();

            // Exit when loading completes
            if (progress == 100) {
                sleep(seconds(1)); // Allow the user to see the "100%" for a moment
                window.close();
            }
        }
    }
private:
    // Handle all events like button clicks and window close of the mainWindow
    void handleEvents() {
        Event event;

        while (mainWindow.pollEvent(event)) {
            //checking if the close (x) button is clicked or not 
            if (event.type == Event::Closed) {
                mainWindow.close(); // Close the window
            }

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                //getting the position of the mouse when left mouse button is clicked
                Vector2i mousePos = Mouse::getPosition(mainWindow);
                Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
                // if the position of mouse is in the button 1 then: 
                if (button1.getGlobalBounds().contains(mousePosF)) {
                    mainWindow.setVisible(false); // mainWindow is hidden 
                    openWindow1();// window1 -> variables window is opened
                }
                //if the mouse position is in the 2nd button then: 
                else if (button2.getGlobalBounds().contains(mousePosF)) {
                    mainWindow.setVisible(false); // hide the mainWindow
                    functionsWindow();// opens the 2nd window -> loops window
                }
            }
        }
    }

    // Render everything to the screen ( on main window)
    void draw() {
        mainWindow.clear(Color::White); // Clear the screen
        mainWindow.draw(backgroundSprite); // Draw the background
        mainWindow.draw(button1);
        mainWindow.draw(text1);
        mainWindow.draw(button2);
        mainWindow.draw(text2);
        mainWindow.draw(button3);
        mainWindow.draw(text3);
        mainWindow.display(); // Display the rendered frame
    }

    // function for the quiz window after the variables task is completed
    void runQuizGame() {
        // Create window
        sf::RenderWindow window(sf::VideoMode(1920, 1080), "Let's Test Your Understandings");
        window.setFramerateLimit(60);

        // Load font
        sf::Font font;
        if (!font.loadFromFile("arial.ttf")) {
            throw std::runtime_error("Font not loaded!");
        }

        // Initialize questions
        std::vector<std::pair<std::string, std::vector<std::string>>> questions = {
            {"What is the capital of France?", {"Berlin", "Madrid", "Paris", "Rome"}},
            {"Which is the largest planet?", {"Earth", "Mars", "Jupiter", "Saturn"}},
            {"Who wrote 'Romeo and Juliet'?", {"Shakespeare", "Dickens", "Austen", "Hemingway"}},
            {"Which element has the chemical symbol 'O'?", {"Oxygen", "Gold", "Silver", "Iron"}},
            {"What is the square root of 16?", {"2", "3", "4", "5"}}
        };
        std::vector<int> correctAnswers = { 2, 2, 0, 0, 2 }; // Correct answers (indexes)

        int currentQuestion = 0;
        int score = 0;
        bool showResult = false;

        // Set up text elements
        sf::Text prompt("", font, 30);
        prompt.setPosition(100, 100);
        prompt.setFillColor(sf::Color::White);

        std::vector<sf::Text> optionTexts(4);
        for (int i = 0; i < 4; ++i) {
            optionTexts[i].setFont(font);
            optionTexts[i].setCharacterSize(25);
            optionTexts[i].setFillColor(sf::Color::White);
            optionTexts[i].setPosition(100, 200 + i * 60);
        }

        sf::Text nextButton("Next", font, 30);
        nextButton.setFillColor(sf::Color::Green);
        nextButton.setPosition(100, 500);

        sf::Text resultText("", font, 30);
        resultText.setPosition(100, 600);
        resultText.setFillColor(sf::Color::Yellow);

        // Main game loop
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
                if (event.type == sf::Event::MouseButtonPressed) {
                    // Handle mouse click events
                    int mouseX = event.mouseButton.x;
                    int mouseY = event.mouseButton.y;

                    // Check if a "Next" button is clicked
                    if (nextButton.getGlobalBounds().contains(mouseX, mouseY)) {
                        if (showResult) {
                            // Move to the next question
                            currentQuestion++;
                            showResult = false;
                            if (currentQuestion >= questions.size()) {
                                currentQuestion = 0;
                                // Optionally, show the score or restart the game
                            }
                        }
                    }
                    else if (!showResult) {
                        // Check if any option is clicked
                        for (int i = 0; i < 4; ++i) {
                            if (optionTexts[i].getGlobalBounds().contains(mouseX, mouseY)) {
                                if (i == correctAnswers[currentQuestion]) {
                                    score++;
                                    resultText.setString("Correct! Score: " + std::to_string(score));
                                }
                                else {
                                    resultText.setString("Wrong! Score: " + std::to_string(score));
                                }
                                showResult = true;
                                break;
                            }
                        }
                    }
                }
            }

            // Display the current question and options
            window.clear(sf::Color::Black);

            prompt.setString(questions[currentQuestion].first);
            window.draw(prompt);

            for (int i = 0; i < 4; ++i) {
                optionTexts[i].setString(questions[currentQuestion].second[i]);
                window.draw(optionTexts[i]);
            }

            if (showResult) {
                window.draw(resultText);
            }

            // Draw the "Next" button
            window.draw(nextButton);

            window.display();
        }
    }
    // function for the quick notes
    void quickNotes() {
        // Create a window with 1920x1080 resolution
        RenderWindow window(VideoMode(1920, 1080), "SFML Text Change on Button Press");

        Font font;
        if (!font.loadFromFile("arial.ttf")) {
            cerr << "Error loading font!" << std::endl;
            return;
        }

        // Load image "character.png"
        Texture characterTexture;
        if (!characterTexture.loadFromFile("assets\\images\\character.png")) {
            cerr << "Error loading image!" << endl;
            return;
        }
        

        Texture characterTextureinv;
        if (!characterTextureinv.loadFromFile("assets\\images\\character_inverted.png")) {
            cerr << "Error loading image!" << endl;
            return;
        }
        Sprite characterSprite(characterTextureinv);
        // Scale the image to 20% of its original size
        characterSprite.setScale(0.1f, 0.1f);

        // Create text objects for each corner
        /*Text topLeftText("Variables can be represented \nas Containers", font, 30);
        Text bottomLeftText("Each variable is stored at a \nspecific address called memory address", font, 30);
        Text topRightText("Every variable contains some \nvalue", font, 30);
        Text bottomRightText("Each variable has a unique name \ncalled identifier", font, 30);*/

        // Set text color
        /*topLeftText.setFillColor(Color::White);
        bottomLeftText.setFillColor(Color::White);
        topRightText.setFillColor(Color::White);
        bottomRightText.setFillColor(Color::White);*/

        // Create a box for the text (RectangleShape)
        RectangleShape textBox(Vector2f(500, 150)); 
        //textBox.setFillColor(Color:: Blue); 

        // Create a Next button (RectangleShape)
        RectangleShape nextButton(Vector2f(200, 50));
        nextButton.setPosition(860.f, 500.f);
        nextButton.setFillColor(Color::Green);

        // Create text for the button
        Text nextButtonText("Next", font, 30);
        nextButtonText.setFillColor(Color::White);
        FloatRect buttonTextRect = nextButtonText.getLocalBounds();
        nextButtonText.setOrigin(buttonTextRect.left + buttonTextRect.width / 2, buttonTextRect.top + buttonTextRect.height / 2);
        nextButtonText.setPosition(nextButton.getPosition().x + nextButton.getSize().x / 2, nextButton.getPosition().y + nextButton.getSize().y / 2);

        // Create Back and Quiz buttons
        RectangleShape backButton(Vector2f(200, 50));
        backButton.setPosition(860.f, 600.f);
        backButton.setFillColor(Color::Blue);

        Text backButtonText("Back", font, 30);
        backButtonText.setFillColor(Color::White);
        FloatRect backButtonTextRect = backButtonText.getLocalBounds();
        backButtonText.setOrigin(backButtonTextRect.left + backButtonTextRect.width / 2, backButtonTextRect.top + backButtonTextRect.height / 2);
        backButtonText.setPosition(backButton.getPosition().x + backButton.getSize().x / 2, backButton.getPosition().y + backButton.getSize().y / 2);

        RectangleShape quizButton(Vector2f(200, 50));
        quizButton.setPosition(860.f, 700.f);
        quizButton.setFillColor(Color::Red);

        Text quizButtonText("Quiz", font, 30);
        quizButtonText.setFillColor(Color::White);
        FloatRect quizButtonTextRect = quizButtonText.getLocalBounds();
        quizButtonText.setOrigin(quizButtonTextRect.left + quizButtonTextRect.width / 2, quizButtonTextRect.top + quizButtonTextRect.height / 2);
        quizButtonText.setPosition(quizButton.getPosition().x + quizButton.getSize().x / 2, quizButton.getPosition().y + quizButton.getSize().y / 2);

        // Variables to control the visibility of the texts
        int currentTextIndex = 0;  // Start with the first text
        //Text* currentText = &topLeftText;  // Start with the text in the top-left corner

        // Position of the text (and image) when displayed
        Vector2f textPosition;

        // Flag for controlling button visibility
        bool isNextButtonVisible = true;
        bool areBackQuizButtonsVisible = false;

        // Main loop
        while (window.isOpen()) {
            // Event handling
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }
                if (event.type == Event::MouseButtonPressed) {
                    if (isNextButtonVisible && nextButton.getGlobalBounds().contains(Vector2f(event.mouseButton.x, event.mouseButton.y))) {
                        // Button is pressed, show next text
                        Color transparentColor(255, 255, 255, 0); // Alpha = 0 for full transparency
                        characterSprite.setColor(transparentColor);
                        textBox.setFillColor(transparentColor);

                        Color opaqueColor(255, 255, 255, 255); // Alpha = 255
                        


                        // Change text position and image position based on current index
                        switch (currentTextIndex) {
                        case 0:
                            textBox.setFillColor(Color::Green);
                            characterSprite.setColor(opaqueColor);
                            textBox.setPosition(350.f, 100.f);
                            characterSprite.setPosition(100.f,100.f);
                            
                            break;
                        case 1:
                            textBox.setFillColor(opaqueColor);
                            characterSprite.setColor(opaqueColor);
                            characterSprite.setPosition(100.f, 700.f);
                            textBox.setPosition(350.f,700.f);
                            break;
                        case 2:
                            textBox.setFillColor(opaqueColor);
                            characterSprite.setColor(opaqueColor);
                            characterSprite.setTexture(characterTexture);
                            characterSprite.setPosition(1700.f, 100.f);
                            textBox.setPosition(1200.f, 20);
                            break;
                        case 3:
                            textBox.setFillColor(opaqueColor);
                            characterSprite.setColor(opaqueColor);
                            characterSprite.setTexture(characterTexture);
                            characterSprite.setPosition(1700.f, 700.f);
                            textBox.setPosition(1200.f, 600.f); 
                            break;
                        }

                        currentTextIndex += 1;
                        // If all texts have been shown, hide the Next button and show the Back/Quiz buttons
                        if (currentTextIndex == 3) {
                            isNextButtonVisible = false;
                            areBackQuizButtonsVisible = true;
                        }
                    }
                }
            }

            // Clear window
            window.clear(Color::Black);

            // Draw the image at the same position as the text
            window.draw(characterSprite);

            // Draw the current text box and text
            if(currentTextIndex!=0)
                window.draw(textBox);
            //window.draw(*currentText);

            // Draw buttons based on visibility
            if (isNextButtonVisible) {
                window.draw(nextButton);
                window.draw(nextButtonText);
            }

            if (areBackQuizButtonsVisible) {
                window.draw(backButton);
                window.draw(backButtonText);
                window.draw(quizButton);
                window.draw(quizButtonText);
            }

            // Display window content
            window.display();
        }
    }


    // Functions to open different windows ( window 1 -> variables ; window 2 -> loops )
    // variable window
    void openWindow1() {
        // RenderWindow is a class in sfml that creates and supports 2d drawings
        RenderWindow subWindow(VideoMode(1920, 1080), "Learn Variables with Game");
        // loading background sound for the mainwindow 
        SoundBuffer VariablesSoundBuffer;
        if (!VariablesSoundBuffer.loadFromFile("music_variables_bg.mp3")) {
            cerr << "Error loading sound!" << endl;
            return;
        }
        Sound VariablesSound(VariablesSoundBuffer);

        // Play variables background sound
        VariablesSound.play();

        // back button to return to the main menu
        RectangleShape backButton(Vector2f(150, 50));
        backButton.setPosition(1770, 0);
        backButton.setFillColor(Color::Red);

        // Creating a text for back button
        Font font;
        if (!font.loadFromFile("arial.ttf")) {
            cerr << "Error loading font!" << endl;
            return;
        }
        Text backButtonText("Main menu", font, 24); // Font size of 24
        backButtonText.setFillColor(Color::White); // Set text color to white
        backButtonText.setPosition(backButton.getPosition().x + 25, backButton.getPosition().y + 10); // Positioning the text on the button

        // Load assets
        Texture containerTexture, characterTexture;
        // loading the container image 
        if (!(containerTexture.loadFromFile("assets\\images\\box.png"))) {
            cerr << "Error loading box image!" << endl;
            return;
        }
        // loading the character image
        if (!characterTexture.loadFromFile("assets\\images\\character.png")) {
            cerr << "Error loading character image!" << endl;
            return;
        }

        // Background for the variables window
        Texture backgroundTexture;
        if (!backgroundTexture.loadFromFile("assets\\images\\variables_bg.png")) {
            cerr << "Error loading background image!" << endl;
            return;
        }
        Sprite background(backgroundTexture);
        // scaling the background to fit the window
        background.setScale(
            static_cast<float>(1920) / backgroundTexture.getSize().x,
            static_cast<float>(1080) / backgroundTexture.getSize().y
        );

        // Add new textures for green and red boxes
        Texture boxGreenTexture, boxRedTexture;
        if (!boxGreenTexture.loadFromFile("assets\\images\\box_green.png")) {
            cerr << "Error loading green box image!" << endl;
            return;
        }
        if (!boxRedTexture.loadFromFile("assets\\images\\box_red.png")) {
            cerr << "Error loading red box image!" << endl;
            return;
        }


        // Setup boxes in a specific sequence
        vector<Sprite> box(7); // 7 boxes in total
        int startX = 650, startY = 450; // Starting position of the 1st line
        int spacingX = 280; // Spacing between boxes horizontally
        int lineSpacingY = 200; // Spacing between lines (vertical)

        // Integer array to store values for each box
        int boxValues[] = { 98765, 20, 30, -96453, 50, -432532, 70 };

        // Generate random memory addresses for each box and stores it in the vector of strings
        vector<string> memoryAddresses(7); // of length 7
        for (int i = 0; i < 7; ++i) {
            memoryAddresses[i] = "0x" + to_string(1000 + (i * 16)); // 0x + 1000
        }

        // Position the first line of 4 boxes
        std::vector<Text> boxTexts(7);
        for (int i = 0; i < 4; ++i) {
            box[i].setTexture(containerTexture);
            box[i].setScale(0.07f, 0.07f);
            int x = startX + i * spacingX; // Evenly spaced along X-axis
            int y = startY; // Fixed Y position for the first line
            box[i].setPosition(x, y);

            // Setup text for memory address
            boxTexts[i].setFont(font);
            boxTexts[i].setString(memoryAddresses[i]);
            boxTexts[i].setCharacterSize(30);
            boxTexts[i].setFillColor(Color::White);
            boxTexts[i].setPosition(x, y - 40); // Position above the box
        }

        // Position the second line of 3 boxes
        int secondLineStartX = 800; // Different starting X position for the second line
        int secondLineStartY = startY + lineSpacingY; // Different starting Y position for the second line
        for (int i = 4; i < 7; ++i) {
            box[i].setTexture(containerTexture);
            box[i].setScale(0.07f, 0.07f);
            int x = secondLineStartX + (i - 4) * spacingX; // Evenly spaced starting from secondLineStartX
            int y = secondLineStartY; // Fixed Y position for the second line
            box[i].setPosition(x, y);

            // Setup text for memory address
            boxTexts[i].setFont(font);
            boxTexts[i].setString(memoryAddresses[i]);
            boxTexts[i].setCharacterSize(30);
            boxTexts[i].setFillColor(Color::White);
            boxTexts[i].setPosition(x, y - 40); // Position above the box minus 40
        }

        // Generate random index
        srand(static_cast<unsigned>(time(0)));
        int randomIndex = rand() % 7; // Random index between 0 and 6

        // Setup character
        Sprite character(characterTexture);
        character.setScale(0.04f, 0.04f);
        character.setPosition(170.f, 130.f);

        // Popup text
        Text popupText("", font, 36); // Text content will be dynamic
        popupText.setFillColor(Color::Red);
        popupText.setPosition(800.f, 100.f);

        Text buttonText("Pick Value", font, 24);
        buttonText.setFillColor(Color::Black);
        buttonText.setPosition(880.f, 160.f);

        RectangleShape popupButton(Vector2f(200.f, 50.f));
        popupButton.setFillColor(Color::Green);
        popupButton.setPosition(850.f, 150.f);

        Text taskText("", font, 36);
        taskText.setFillColor(Color::Yellow);
        taskText.setPosition(700.f, 10.f);
        taskText.setString("Find the memory address: " + memoryAddresses[randomIndex]);

        Text feedbackText("", font, 36); // Feedback for incorrect actions
        feedbackText.setFillColor(Color::Red);
        feedbackText.setPosition(390.f, 100.f);
        // measuring the elapsed time for the feedback
        Clock feedbackClock;
        bool displayFeedback = false;

        bool popupVisible = false;
        int currentBoxValue = -1; // Value of the currently hovered box

        bool taskCompleted = false;

        // Loading the sound for completion
        SoundBuffer completionSoundBuffer;
        if (!completionSoundBuffer.loadFromFile("success.mp3")) {
            cerr << "Error loading sound!" << endl;
            return;
        }
        Sound completionSound(completionSoundBuffer);
        // loding the sound for wrong box selected
        SoundBuffer WrongSoundBuffer;
        if (!WrongSoundBuffer.loadFromFile("wrong.mp3")) {
            cerr << "Error loading sound!" << endl;
            return;
        }
        Sound WrongSound(WrongSoundBuffer);

        // Game loop
        while (subWindow.isOpen()) {
            Event event;
            while (subWindow.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    subWindow.close();
                }
            }

            // Character movement logic
            if (event.type == Event::KeyPressed) {
                FloatRect characterBounds = character.getGlobalBounds(); // Get the character's size and position
                Vector2u windowSize = subWindow.getSize();              // Get the window size

                // Move Up
                if (Keyboard::isKeyPressed(Keyboard::Up) && characterBounds.top > 0) {
                    character.move(0, -1);
                }
                // Move Down
                if (Keyboard::isKeyPressed(Keyboard::Down) && characterBounds.top + characterBounds.height < windowSize.y) {
                    character.move(0, 1);
                }
                // Move Left
                if (Keyboard::isKeyPressed(Keyboard::Left) && characterBounds.left > 0) {
                    character.move(-1, 0);
                }
                // Move Right
                if (Keyboard::isKeyPressed(Keyboard::Right) && characterBounds.left + characterBounds.width < windowSize.x) {
                    character.move(1, 0);
                }
            }

            // Reset all boxes to default texture
            for (auto& b : box) {
                b.setTexture(containerTexture);
            }

            // Check collision and update box texture
            popupVisible = false;
            currentBoxValue = -1; // Reset the value
            for (int i = 0; i < box.size(); ++i) {
                if (character.getGlobalBounds().intersects(box[i].getGlobalBounds())) {
                    popupVisible = true;
                    currentBoxValue = boxValues[i]; // Get the value of the hovered box

                    // Change texture based on match
                    if (currentBoxValue == boxValues[randomIndex]) {
                        box[i].setTexture(boxGreenTexture);
                    }
                    else {
                        box[i].setTexture(boxRedTexture);
                    }
                }
            }

            // Handle button click
            if (Mouse::isButtonPressed(Mouse::Left)) {
                Vector2i mousePos = Mouse::getPosition(subWindow);
                FloatRect buttonBounds = popupButton.getGlobalBounds();
                if (buttonBounds.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    feedbackClock.restart();
                    displayFeedback = true;

                    if (!popupVisible) {
                        feedbackText.setString("No box selected!");
                    }
                    else if (currentBoxValue != boxValues[randomIndex]) {
                        feedbackText.setString("Wrong box selected!");
                        // Play wrong box sound
                        WrongSound.play();
                    }
                    else {
                        taskCompleted = true;
                        // Play completion sound
                        completionSound.play();
                    }
                }

                // Check if back button is clicked
                FloatRect backButtonBounds = backButton.getGlobalBounds();
                if (backButtonBounds.contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    subWindow.close(); // Close the current window to go back to the main menu
                    mainWindow.setVisible(true);
                }
            }

            // Clear feedback after 2 seconds
            if (displayFeedback && feedbackClock.getElapsedTime().asSeconds() > 2) {
                feedbackText.setString("");
                displayFeedback = false;
            }

            // Update popup text with the current box value
            if (popupVisible && currentBoxValue != -1) {
                popupText.setString("Value: " + to_string(currentBoxValue));
            }
            else {
                popupText.setString("");
            }

            // Render components (remains the same)
            subWindow.clear(Color::Black);
            subWindow.draw(background); // Draw background first
            for (const auto& barrel : box) {
                subWindow.draw(barrel);
            }

            for (const auto& text : boxTexts) {
                subWindow.draw(text);
            }

            subWindow.draw(character);
            subWindow.draw(taskText);

            if (!feedbackText.getString().isEmpty()) {
                subWindow.draw(feedbackText);
            }

            if (popupVisible) {
                subWindow.draw(popupText);
                subWindow.draw(popupButton);
                subWindow.draw(buttonText);
            }
            // display the small window after the task is completed 
            if (taskCompleted) {

                RectangleShape dialogBox(Vector2f(1200.f, 400.f));
                dialogBox.setFillColor(Color(0, 0, 0, 200));
                dialogBox.setOutlineColor(Color::White);
                dialogBox.setOutlineThickness(8.f);
                dialogBox.setPosition(400.f, 350.f);

                RectangleShape buttonQuiz(Vector2f(200, 100));
                buttonQuiz.setPosition(400.f, 350.f);
                buttonQuiz.setFillColor(Color::Yellow);

                Text buttonText("Start Quiz", font, 30);
                buttonText.setFillColor(Color::Black);

                RectangleShape buttonNotes(Vector2f(200, 100));
                buttonNotes.setPosition(600.f, 350.f);
                buttonNotes.setFillColor(Color::Red);

                Text notesText("Quick Notes", font, 30);
                notesText.setFillColor(Color::Black);

                // Center the text in the button
                FloatRect textRect = notesText.getLocalBounds();
                notesText.setOrigin(textRect.left + textRect.width / 2, textRect.top + textRect.height / 2);
                notesText.setPosition(buttonNotes.getPosition().x + buttonNotes.getSize().x / 2,
                    buttonNotes.getPosition().y + buttonNotes.getSize().y / 2);

                // Center the text in the button
                textRect = buttonText.getLocalBounds();
                buttonText.setOrigin(textRect.left + textRect.width / 2, textRect.top + textRect.height / 2);
                buttonText.setPosition(buttonQuiz.getPosition().x + buttonQuiz.getSize().x / 2,
                    buttonQuiz.getPosition().y + buttonQuiz.getSize().y / 2);

                Text successText("Task Done!\nA container represents a variable.\nThat is stored at a memory address.\nEach container contains a value ", font, 55);
                successText.setFillColor(Color::Green);
                successText.setPosition(710.f, 450.f);

                if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                    //getting the position of the mouse when left mouse button is clicked
                    Vector2i mousePos = Mouse::getPosition(subWindow);
                    Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
                    // if the position of mouse is in the button 1 then: 
                    if (buttonQuiz.getGlobalBounds().contains(mousePosF)) {
                        subWindow.close(); // mainWindow is hidden 
                        runQuizGame();// quiz game
                    }
                    else if (buttonNotes.getGlobalBounds().contains(mousePosF)) {
                        subWindow.close(); // mainWindow is hidden 
                        quickNotes();// quick notes
                    }
                }
                subWindow.draw(dialogBox);
                subWindow.draw(successText);
                subWindow.draw(buttonQuiz);
                subWindow.draw(buttonText);
                subWindow.draw(buttonNotes);
                subWindow.draw(notesText);

            }

            subWindow.draw(backButton);  // Draw the back button
            subWindow.draw(backButtonText);  // Draw the text on the back button

            subWindow.display();

            // Draw the back button and its text
            subWindow.draw(backButton);
            subWindow.draw(backButtonText);

            subWindow.display();

            subWindow.draw(backButton);  // Draw the back button
            subWindow.draw(backButtonText);  // Draw the text on the back button

            subWindow.display();
           }
    }
    // code for the loops window
    void functionsWindow()
    {
        // Create the SFML window with the given dimensions
        RenderWindow window(VideoMode(1920, 1080), "SFML Window with Buttons");

        //// Load center image
        //sf::Texture centerImageTexture;
        //if (!centerImageTexture.loadFromFile("assets\\images\\sewing.png")) {
        //    std::cerr << "Error loading center image!" << std::endl;
        //    return;
        //}
        //sf::Sprite centerImageSprite(centerImageTexture);
        //centerImageSprite.setPosition(960.f,540.f);

        Texture machinePicTexture,ovenTexture;
        if (!machinePicTexture.loadFromFile("assets\\images\\machine.png") && !ovenTexture.loadFromFile("assets\\images\\oven.png")) {
            // Error loading the image
            cerr << "Error loading image! ";
        }

        Sprite machinePicSprite;
        machinePicSprite.setTexture(machinePicTexture);
        machinePicSprite.setPosition(1000.f, 350.f);
        machinePicSprite.setScale(0.6, 0.6);


        // Create buttons for navigation bar
        RectangleShape funcButton1(Vector2f(200.f, 50.f));
        funcButton1.setFillColor(Color::Red);
        funcButton1.setPosition(300.f, 20.f);

        RectangleShape funcButton2(Vector2f(200.f, 50.f));
        funcButton2.setFillColor(Color::Blue);
        funcButton2.setPosition(550.f, 20.f);

        RectangleShape funcButton3(Vector2f(200.f, 50.f));
        funcButton3.setFillColor(Color::Red);
        funcButton3.setPosition(800.f, 20.f);

        RectangleShape funcButton4(Vector2f(200.f, 50.f));
        funcButton4.setFillColor(Color::Blue);
        funcButton4.setPosition(1050.f, 20.f);

        RectangleShape funcButton5(Vector2f(200.f, 50.f));
        funcButton5.setFillColor(Color::Red);
        funcButton5.setPosition(1300.f, 20.f);

        // Create text for the buttons
        sf::Text button1text("Bake Function", font, 30);
        button1text.setFillColor(sf::Color::White);
        button1text.setPosition(350.f, 30.f); // Center text on button 1

        sf::Text button2text("Sum Function", font, 30);
        button2text.setFillColor(sf::Color::White);
        button2text.setPosition(600.f, 30.f); // Center text on button 2

        sf::Text button3text("Button 3", font, 30);
        button3text.setFillColor(sf::Color::White);
        button3text.setPosition(850.f, 30.f); // Center text on button 3

        sf::Text button4text("Button 4", font, 30);
        button4text.setFillColor(sf::Color::White);
        button4text.setPosition(1100.f, 30.f); // Center text on button 4

        sf::Text button5text("Button 5", font, 30);
        button5text.setFillColor(sf::Color::White);
        button5text.setPosition(1350.f, 30.f); // Center text on button 5

        // Main loop
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                }
                if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
                    //getting the position of the mouse when left mouse button is clicked
                    Vector2i mousePos = Mouse::getPosition(window);
                    Vector2f mousePosF(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
                    // if the position of mouse is in the button 1 then: 
                    if (funcButton1.getGlobalBounds().contains(mousePosF)) {
                        machinePicSprite.setTexture(ovenTexture);
                    }
                    //else if (buttonNotes.getGlobalBounds().contains(mousePosF)) {
                    //    subWindow.close(); // mainWindow is hidden 
                    //    quickNotes();// quick notes
                    //}
                }
            }

            // Clear the window with black color
            window.clear(sf::Color::Black);

            window.draw(funcButton1);
            window.draw(funcButton2);
            window.draw(funcButton3);
            window.draw(funcButton4);
            window.draw(funcButton5);

            window.draw(button1text);
            window.draw(button2text);
            window.draw(button3text);
            window.draw(button4text);
            window.draw(button5text);

            window.draw(machinePicSprite);
            // Display the contents of the window
            window.display();
        }
    }
    

};

int main() {
    Application app;
    app.load_bar();// Create the application object

    if (!app.loadAssets()) {
        return -1; // Exit if assets couldn't be loaded
    }
    app.setupUImainWindow(); // Set up the user interface
    app.run();    // Run the main application loop

    return 0;
}
