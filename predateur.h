#ifndef PREDATEUR_H
#define PREDATEUR_H

#include "poisson.h"


class Predateur : public Poisson
{
public:
    Predateur(glm::vec3 position, glm::vec3 vitesse);

    // poissons : les proies ; autres_predateurs : tous les prédateurs (vus comme des Poisson)
    void deplacement(std::vector<Poisson> poissons, std::vector<Poisson> autres_predateurs,
                     glm::vec3 dimensions_aquarium, const std::vector<Obstacle>& obstacles);

private:

    static inline float distance_chasse = 10.0f;

    static inline float distance_separation = 10.0f;
};

#endif // PREDATEUR_H
