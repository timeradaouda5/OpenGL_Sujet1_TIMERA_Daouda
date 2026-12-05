#ifndef AQUARIUM_H
#define AQUARIUM_H

#include <vector>
#include "poisson.h"
#include "predateur.h"

class Aquarium
{
public:
    // nb_predateurs
    Aquarium(int n, glm::vec3 dimensions_aquarium, int nb_predateurs = 0);
    glm::vec3 get_dimensions();
    std::vector<Poisson> get_poissons();
    std::vector<Predateur> get_predateurs();
    void update();
    // obstacle (algue, rocher) contourné par les poissons et les prédateurs
    void ajouter_obstacle(glm::vec3 base, float rayon, float hauteur);
private:
    glm::vec3 dimensions_aquarium;
    std::vector<Poisson> liste_poissons;
    std::vector<Predateur> liste_predateurs;
    std::vector<Obstacle> liste_obstacles;

};

#endif // AQUARIUM_H
