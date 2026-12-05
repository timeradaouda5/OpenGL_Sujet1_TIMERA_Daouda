#include "suivipoissoncontrols.h"

#include <cmath>

SuiviPoissonControls::SuiviPoissonControls(GLFWwindow *window, Camera *camera)
    : Controls(window, camera), m_position(0, 0, 0), m_direction(1, 0, 0)
{
}

void SuiviPoissonControls::setCible(glm::vec3 position, glm::vec3 direction)
{
    m_position = position;
    m_direction = glm::normalize(direction);
}

void SuiviPoissonControls::update(float deltaTime, Shader *shader)
{

    m_Camera->position = m_position + m_direction * 2.2f;


    m_Camera->horizontalAngle = std::atan2(m_direction.x, m_direction.z);

    float angleVertical = std::asin(glm::clamp(m_direction.y, -1.0f, 1.0f));

    m_Camera->verticalAngle = glm::clamp(angleVertical, -1.45f, 1.45f);
}
