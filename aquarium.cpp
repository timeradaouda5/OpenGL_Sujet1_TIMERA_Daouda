#include "aquarium.h"
#include <random>
#include <glm/glm.hpp>
#include "iostream"

Aquarium::Aquarium(int n, glm::vec3 dimensions_aquarium, int nb_predateurs):dimensions_aquarium(dimensions_aquarium){
    this->liste_poissons = std::vector<Poisson>();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> disx(0.0, dimensions_aquarium.x);
    std::uniform_real_distribution<> disy(0.0, dimensions_aquarium.y);
    std::uniform_real_distribution<> disz(0.0, dimensions_aquarium.z);
    std::uniform_real_distribution<> disv(0.0, 1.0);
    for (int i=0; i<n; i++){
        float x = disx(gen);
        float y = disy(gen);
        float z = disz(gen);
        float vx = disv(gen);
        float vy = disv(gen);
        float vz = disv(gen);

        glm::vec3 position(x,y,z);
        glm::vec3 vitesse(vx,vy,vz);

        liste_poissons.push_back(Poisson(position, glm::normalize(vitesse)));
    }

    // prédateurs : position et direction au hasard
    for (int i=0; i<nb_predateurs; i++){
        glm::vec3 position(disx(gen), disy(gen), disz(gen));
        glm::vec3 vitesse(disv(gen), disv(gen), disv(gen));
        liste_predateurs.push_back(Predateur(position, glm::normalize(vitesse)));
    }
}
glm::vec3 Aquarium::get_dimensions(){
    return this->dimensions_aquarium;
}
std::vector<Poisson> Aquarium::get_poissons(){
    return this->liste_poissons;
}
std::vector<Predateur> Aquarium::get_predateurs(){
    return this->liste_predateurs;
}
void Aquarium::update(){
    for (Poisson &poisson : liste_poissons){
        poisson.deplacement(liste_poissons, dimensions_aquarium, liste_obstacles);
    }

    // prédateurs vus comme des Poisson (pour qu'ils s'écartent les uns des autres)
    std::vector<Poisson> autres_predateurs(liste_predateurs.begin(), liste_predateurs.end());
    for (Predateur &predateur : liste_predateurs){
        predateur.deplacement(liste_poissons, autres_predateurs, dimensions_aquarium, liste_obstacles);

        // un poisson est mangé s'il est plus près que le pas du prédateur ; parcours à l'envers pour pouvoir supprimer
        for (int i = (int) liste_poissons.size() - 1; i >= 0; i--){
            if (predateur.distance(liste_poissons[i]) < predateur.get_pas()){
                liste_poissons.erase(liste_poissons.begin() + i);
            }
        }
    }
}

void Aquarium::ajouter_obstacle(glm::vec3 base, float rayon, float hauteur){
    liste_obstacles.push_back({base, rayon, hauteur});
}
