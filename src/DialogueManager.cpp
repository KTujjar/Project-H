#include "DialogeManager.hpp"

DialogueManager::DialogueManager(SDL_Renderer* renderer, int screenWidth, int screenHeight)
    : renderer(renderer), currentLine(0), active(false),
      visibleText(""), lastUpdate(SDL_GetTicks()), charIndex(0),
      screenWidth(screenWidth), screenHeight(screenHeight) 
{

    font = TTF_OpenFont("../assets/Fonts/arial.ttf", 24);
    if (!font) {
        SDL_Log("Failed to load font: %s", SDL_GetError());
    }
}

DialogueManager::~DialogueManager()
{
    if(font) TTF_CloseFont(font);
}

void DialogueManager::setDialogue(const std::vector<DialogueLine>& lines) {
    dialogue = lines;
    currentLine = 0;
    active = true;
    visibleText = "";
    charIndex = 0;
    lastUpdate = SDL_GetTicks();
}

void DialogueManager::nextLine() {
    if (currentLine + 1 < dialogue.size()) {
        currentLine++;
        visibleText = "";
        charIndex = 0;
        lastUpdate = SDL_GetTicks();
    } else {
        active = false;
    }
}

void DialogueManager::render() {
    if (!active || dialogue.empty()) return;
    // Draw box
    SDL_FRect box = {0, (float)screenHeight - 150, (float)screenWidth, 150};
    if(!SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND))
    {
        SDL_Log("1");
    }
    if(!SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200))
    {
        SDL_Log("2");
    }
    if(!SDL_RenderFillRect(renderer, &box))
    {
        SDL_Log("3");
    }

    // Typewriter update
    if (SDL_GetTicks() - lastUpdate > 40 && charIndex < dialogue[currentLine].text.size()) {
        visibleText += dialogue[currentLine].text[charIndex++];
        lastUpdate = SDL_GetTicks();
    }
    // Render speaker name
    SDL_Surface* nameSurface = TTF_RenderText_Blended(font, dialogue[currentLine].speaker.c_str(), dialogue[currentLine].speaker.size(), {200, 200, 255, 255});
    SDL_Texture* nameTexture = SDL_CreateTextureFromSurface(renderer, nameSurface);
    SDL_FRect nameDst = {20, (float)screenHeight - 180, (float)nameSurface->w, (float)nameSurface->h};
    if(!SDL_RenderTexture(renderer, nameTexture, nullptr, &nameDst))
    {
        SDL_Log("4");
    }
    SDL_DestroySurface(nameSurface);
    SDL_DestroyTexture(nameTexture);

    // Render wrapped dialogue text ERROR HERE
    SDL_Surface* textSurface = TTF_RenderText_Blended_Wrapped(font, visibleText.c_str(), 0, {255, 255, 255, 255}, (int)(box.w - 40));
    SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
    
    if(!textSurface){
        SDL_Log("FAILED TO REnder TEXTURE: %s", SDL_GetError());
        return;
    }

    if (!textTexture) {
        SDL_Log("Failed to create texture: %s", SDL_GetError());
        SDL_DestroySurface(textSurface);
        return;
    }

    SDL_FRect textDst = {box.x + 20, box.y + 20,(float)textSurface->w, (float)textSurface->h};

    if(!SDL_RenderTexture(renderer, textTexture, nullptr, &textDst))
    {
        SDL_Log("5");
    }
    SDL_DestroySurface(textSurface);
    SDL_DestroyTexture(textTexture);

}

bool DialogueManager::isActive() const {
    return active;
}