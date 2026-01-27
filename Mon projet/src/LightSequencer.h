#pragma once
#include <vector>
#include <array>

struct LightSource {
    bool active;
    std::array<float, 3> color;      // Couleur actuelle RGB [0-1]
    std::array<float, 3> targetColor; // Couleur cible pour transition
    float intensity;
    float x, y;                       // Position dans la zone
    float size;                       // Taille de la lumière
    float speedMultiplier;            // Multiplicateur de vitesse individuel
    bool colorAnimation;              // Active/désactive l'animation de couleur
    float colorAnimationTime;         // Timer pour l'animation
    
    LightSource() 
        : active(false), 
          color{1.0f, 1.0f, 1.0f}, 
          targetColor{1.0f, 1.0f, 1.0f},
          intensity(1.0f),
          x(0.0f), y(0.0f),
          size(20.0f),
          speedMultiplier(1.0f),
          colorAnimation(false),
          colorAnimationTime(0.0f) {}
};

class LightSequencer {
public:
    explicit LightSequencer(int stepCount = 16);

    void update(float deltaTime);
    void nextStep();
    void toggleRunning();
    
    bool isRunning() const;
    int  getStepCount() const;
    int  getCurrentStep() const;
    
    // Gestion des steps
    bool isStepActive(int step) const;
    void toggleStep(int step);
    
    // Gestion des couleurs
    void setStepColor(int step, float r, float g, float b);
    std::array<float, 3> getStepColor(int step) const;
    
    // Animation de couleur
    void setStepColorAnimation(int step, bool enabled);
    bool getStepColorAnimation(int step) const;
    void setStepTargetColor(int step, float r, float g, float b);
    
    // Gestion de l'intensité
    void setStepIntensity(int step, float intensity);
    float getStepIntensity(int step) const;
    
    // Gestion de la position
    void setStepPosition(int step, float x, float y);
    std::array<float, 2> getStepPosition(int step) const;
    
    // Gestion de la taille
    void setStepSize(int step, float size);
    float getStepSize(int step) const;
    
    // Gestion de la vitesse individuelle
    void setStepSpeed(int step, float speed);
    float getStepSpeed(int step) const;
    
    // Contrôle du rythme global
    void setBPM(float bpm);
    float getBPM() const;
    
    // Ajout/suppression de sources
    void addLight(float x, float y);
    void removeLight(int index);
    int getLightCount() const;
    
    // Accès direct aux sources
    const std::vector<LightSource>& getLights() const;

private:
    bool running;
    int currentStep;
    int stepCount;
    float bpm;
    float stepDuration;
    float elapsedTime;
    std::vector<LightSource> lights;
    
    void updateStepDuration();
    void updateColorAnimations(float deltaTime);
};