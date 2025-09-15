#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include <vector>

struct DialogueLine {
    std::string speaker;
    std::string text;
};

class DialogueManager {
public:
    DialogueManager(SDL_Renderer* renderer, int screenWidth, int screenHeight);
    ~DialogueManager();

    void setDialogue(const std::vector<DialogueLine>& lines);
    void setActive(bool temp);
    void nextLine();
    void render();
    bool isActive() const;

private:
    SDL_Renderer* renderer;
    TTF_Font* font = nullptr;
    std::vector<DialogueLine> dialogue;
    size_t currentLine;
    bool active;

    // Typewriter effect
    std::string visibleText;
    Uint32 lastUpdate;
    size_t charIndex;

    int screenWidth;
    int screenHeight;
};