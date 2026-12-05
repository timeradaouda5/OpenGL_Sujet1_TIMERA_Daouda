#ifndef SUIVIPOISSONCONTROLS_H
#define SUIVIPOISSONCONTROLS_H

#include "controls.h"

// Contrôle "suivi de poisson" : la caméra suit le poisson et l'utilisateur ne peut pas la bouger.
class SuiviPoissonControls : public Controls
{
public:
    SuiviPoissonControls(GLFWwindow* window, Camera *camera);

    // position et direction du poisson suivi
    void setCible(glm::vec3 position, glm::vec3 direction);

    // place et oriente la caméra
    void update(float deltaTime, Shader *shader) override;

private:
    glm::vec3 m_position;
    glm::vec3 m_direction;
};

#endif // SUIVIPOISSONCONTROLS_H
