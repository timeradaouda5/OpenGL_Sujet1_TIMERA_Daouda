#include "predateur.h"

Predateur::Predateur(glm::vec3 position, glm::vec3 vitesse) : Poisson(position, vitesse)
{
    // un poisson avance de 0.5 par tour
    this->pas = 0.4f;
    this->taille_corps = 5.0f;
}

void Predateur::deplacement(std::vector<Poisson> poissons, std::vector<Poisson> autres_predateurs,
                            glm::vec3 dimensions_aquarium, const std::vector<Obstacle>& obstacles)
{
    // murs et obstacles en priorité, comme les poissons
    if (!this->eviter_mur(dimensions_aquarium) && !this->eviter_obstacles(obstacles)) {

        // écart avec les autres prédateurs
        glm::vec3 repulsion(0.0f);
        for (Poisson &autre : autres_predateurs) {
            float d = this->distance(autre);
            if (d > 0.0001f && d < distance_separation) {
                repulsion += glm::normalize(this->position - autre.get_position()) * (1.0f - d / distance_separation);
            }
        }
        if (glm::length(repulsion) > 0.0001f) {
            this->vitesse = glm::normalize(this->vitesse + repulsion * 0.5f);
        }

        // poisson le plus proche à moins de distance_chasse
        int indice_proche = -1;
        float distance_min = distance_chasse;
        for (int i = 0; i < (int) poissons.size(); i++) {
            float d = this->distance(poissons[i]);
            if (d < distance_min) {
                distance_min = d;
                indice_proche = i;
            }
        }

        if (indice_proche != -1) {
            // proie proche : on tourne vers elle
            glm::vec3 direction = poissons[indice_proche].get_position() - this->position;
            if (glm::length(direction) > 0.0001f) {
                direction = glm::normalize(direction);
                glm::vec3 nouvelle_vitesse = this->vitesse + direction * 0.5f;
                if (glm::length(nouvelle_vitesse) > 0.0001f) {
                    this->vitesse = glm::normalize(nouvelle_vitesse);
                } else {
                    this->vitesse = direction;
                }
            }
        } else if (!poissons.empty()) {
            // sinon : comportement d'un poisson
            if (!this->eviter_poisson(poissons, dimensions_aquarium)) {
                this->aligner(poissons);
            }
        }
    }

    // avance (pas du prédateur) sans entrer dans un obstacle
    glm::vec3 ancienne = this->position;
    this->bouger();
    if (this->dans_obstacle(this->position, obstacles) && !this->dans_obstacle(ancienne, obstacles)) {
        this->position = ancienne;
        this->vitesse = glm::normalize(glm::vec3(-this->vitesse.x, this->vitesse.y + 0.3f, -this->vitesse.z));
    }
}
