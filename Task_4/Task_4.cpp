#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include "raylib.h"

#pragma execution_character_set("utf-8")

using namespace std;

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 650;
const int MAX_ATTEMPTS = 5;

// Матриця англійських слів
const vector<vector<char>> WORDS = {
    { 'c', 'a', 't' },
    { 'd', 'o', 'g' },
    { 'b', 'o', 'o', 'k' },
    { 's', 'u', 'n' },
    { 'w', 'o', 'r', 'd' },
    { 'a', 'p', 'p', 'l', 'e' },
    { 'h', 'o', 'u', 's', 'e' },
    { 'f', 'l', 'o', 'w', 'e', 'r' }
};

vector<char> secretWord;
vector<bool> revealed;

string letterInput = "";
string positionInput = "";

int wrongAttempts = 0;

bool gameOver = false;
bool won = false;

bool letterFocused = false;
bool positionFocused = false;

string message = "";

Font gameFont;

// Початок нової гри
void StartGame()
{
    int randomIndex = rand() % WORDS.size();

    secretWord = WORDS[randomIndex];

    revealed.assign(secretWord.size(), false);

    wrongAttempts = 0;
    gameOver = false;
    won = false;

    letterInput = "";
    positionInput = "";

    letterFocused = false;
    positionFocused = false;

    message = "Введіть англійську літеру та її позицію!";
}

// Формування прихованого слова
string GetHiddenWord()
{
    string result = "";

    for (int i = 0; i < secretWord.size(); i++)
    {
        if (revealed[i])
            result += secretWord[i];
        else
            result += '*';

        result += " ";
    }

    return result;
}

// Перевірка введеної літери
void CheckGuess()
{
    if (letterInput.empty() || positionInput.empty())
    {
        message = "Заповніть обидва поля!";
        return;
    }

    if (letterInput.size() != 1 ||
        !isalpha((unsigned char)letterInput[0]))
    {
        message = "Введіть одну англійську літеру!";
        return;
    }

    char letter = (char)tolower((unsigned char)letterInput[0]);

    // Перевірка позиції
    for (char c : positionInput)
    {
        if (!isdigit((unsigned char)c))
        {
            message = "Позиція повинна бути числом!";
            return;
        }
    }

    int position = stoi(positionInput);

    if (position < 1 || position > secretWord.size())
    {
        message = "Такої позиції не існує!";
        return;
    }

    // Перевірка правильної відповіді
    if (secretWord[position - 1] == letter)
    {
        if (revealed[position - 1])
        {
            message = "Ця літера вже відкрита!";
        }
        else
        {
            revealed[position - 1] = true;
            message = "Правильно! Ви вгадали літеру!";
        }
    }
    else
    {
        wrongAttempts++;
        message = "Неправильно! Спробуйте ще раз.";
    }

    letterInput = "";
    positionInput = "";

    // Перевірка перемоги
    bool allRevealed = true;

    for (bool value : revealed)
    {
        if (!value)
        {
            allRevealed = false;
            break;
        }
    }

    if (allRevealed)
    {
        won = true;
        gameOver = true;
        message = "Вітаємо! Ви вгадали слово!";
    }

    // Перевірка кількості невдалих спроб
    if (wrongAttempts >= MAX_ATTEMPTS && !won)
    {
        gameOver = true;
        message = "Спроби закінчилися!";
    }
}

// Малювання тексту
void DrawGameText(
    const string& text,
    int x,
    int y,
    int size,
    Color color)
{
    DrawTextEx(
        gameFont,
        text.c_str(),
        Vector2{ (float)x, (float)y },
        (float)size,
        1,
        color
    );
}

// Поле введення
void DrawInputField(
    Rectangle rect,
    const string& value,
    bool focused,
    const string& placeholder)
{
    Color borderColor = focused ? BLUE : DARKGRAY;

    DrawRectangleRec(rect, RAYWHITE);
    DrawRectangleLinesEx(rect, 2, borderColor);

    string displayedText = value.empty() ? placeholder : value;

    DrawGameText(
        displayedText,
        (int)rect.x + 10,
        (int)rect.y + 12,
        20,
        value.empty() ? GRAY : BLACK
    );
}

// Кнопка
bool DrawButton(Rectangle rect, const string& text)
{
    Vector2 mouse = GetMousePosition();

    bool hovered = CheckCollisionPointRec(mouse, rect);

    Color color = hovered ? SKYBLUE : BLUE;

    DrawRectangleRounded(rect, 0.2f, 10, color);

    Vector2 textSize = MeasureTextEx(
        gameFont,
        text.c_str(),
        20,
        1
    );

    DrawTextEx(
        gameFont,
        text.c_str(),
        Vector2{
            rect.x + rect.width / 2 - textSize.x / 2,
            rect.y + rect.height / 2 - textSize.y / 2
        },
        20,
        1,
        WHITE
    );

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

// Введення тексту з клавіатури
void ReadTextInput(string& input, int maxLength)
{
    int key = GetCharPressed();

    while (key > 0)
    {
        // Дозволяємо лише англійські літери
        if ((key >= 'a' && key <= 'z') ||
            (key >= 'A' && key <= 'Z'))
        {
            if (input.size() < maxLength)
                input += (char)key;
        }

        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !input.empty())
    {
        input.pop_back();
    }
}

int main()
{
    srand((unsigned int)time(nullptr));

    InitWindow(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        "Гра Вгадай слово"
    );

    SetTargetFPS(60);

    // Завантаження шрифту з підтримкою української мови
    int codepoints[352];

    for (int i = 0; i < 96; i++)
        codepoints[i] = 32 + i;

    for (int i = 0; i < 256; i++)
        codepoints[96 + i] = 1024 + i;

    gameFont = LoadFontEx(
        "C:/Windows/Fonts/arial.ttf",
        32,
        codepoints,
        352
    );

    if (gameFont.texture.id == 0)
    {
        CloseWindow();
        return 1;
    }

    StartGame();

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        Rectangle letterRect = { 230, 270, 340, 45 };
        Rectangle positionRect = { 230, 350, 340, 45 };

        // Вибір поля введення
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !gameOver)
        {
            letterFocused = CheckCollisionPointRec(mouse, letterRect);
            positionFocused = CheckCollisionPointRec(mouse, positionRect);
        }

        // Введення англійської літери
        if (letterFocused && !gameOver)
        {
            ReadTextInput(letterInput, 1);
        }

        // Введення позиції
        if (positionFocused && !gameOver)
        {
            int key = GetCharPressed();

            while (key > 0)
            {
                if (key >= '0' && key <= '9' &&
                    positionInput.size() < 2)
                {
                    positionInput += (char)key;
                }

                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) &&
                !positionInput.empty())
            {
                positionInput.pop_back();
            }
        }

        // Перевірка клавішею Enter
        if (!gameOver && IsKeyPressed(KEY_ENTER))
        {
            CheckGuess();
        }

        BeginDrawing();

        ClearBackground(Color{ 245, 248, 255, 255 });

        DrawGameText(
            "ГРА «ВГАДАЙ СЛОВО»",
            220, 45, 32, DARKBLUE
        );

        DrawGameText(
            "Відкрийте всі літери, вводячи їх та відповідні позиції.",
            100, 105, 18, DARKGRAY
        );

        DrawGameText(
            "Загадане слово:",
            230, 175, 22, BLACK
        );

        DrawGameText(
            GetHiddenWord(),
            320, 215, 35, DARKBLUE
        );

        DrawGameText(
            "Літера:",
            230, 245, 18, DARKGRAY
        );

        DrawInputField(
            letterRect,
            letterInput,
            letterFocused,
            "Введіть англійську літеру"
        );

        DrawGameText(
            "Позиція:",
            230, 325, 18, DARKGRAY
        );

        DrawInputField(
            positionRect,
            positionInput,
            positionFocused,
            "Введіть позицію"
        );

        DrawGameText(
            "Невдалі спроби: " +
            to_string(wrongAttempts) +
            " / " + to_string(MAX_ATTEMPTS),
            230, 420, 20, RED
        );

        DrawGameText(
            message,
            150, 465, 20, DARKGREEN
        );

        if (!gameOver)
        {
            if (DrawButton(
                Rectangle{ 300, 510, 200, 45 },
                "Перевірити"))
            {
                CheckGuess();
            }
        }
        else
        {
            if (won)
            {
                DrawGameText(
                    "Ви перемогли!",
                    310, 505, 25, GREEN
                );
            }
            else
            {
                string answer = "Загадане слово: ";

                for (char c : secretWord)
                    answer += c;

                DrawGameText(
                    answer,
                    250, 505, 22, RED
                );
            }

            if (DrawButton(
                Rectangle{ 300, 560, 200, 40 },
                "Нова гра"))
            {
                StartGame();
            }
        }

        EndDrawing();
    }

    UnloadFont(gameFont);
    CloseWindow();

    return 0;
}