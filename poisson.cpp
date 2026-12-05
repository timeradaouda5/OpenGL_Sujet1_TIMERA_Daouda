#include "poisson.h"
#include "glm/ext/vector_common.hpp"
#include "iostream"

Poisson::Poisson(glm::vec3 position, glm::vec3 vitesse):position(position), vitesse(vitesse), pas(0.5f) {

}

float Poisson::distance(Poisson poisson){
    return glm::length(this->position-poisson.position);
}

void Poisson::bouger(){
    this->position+=this->vitesse * this->pas;
}

bool Poisson::operator==(Poisson& poisson){
    return (this->distance(poisson)==0);
}

bool Poisson::operator!=(Poisson& poisson){
    return !(poisson==*this);
}

bool Poisson::eviter_mur(glm::vec3 dimensions_aquarium){
    // marge avec les murs : le nez dépasse du centre de taille_corps
    float marge = this->taille_corps + this->pas + 1.0f;   // +1 pour la largeur et la hauteur du corps

    bool mur_detecte = false;

    // par axe : demi-tour si le poisson est près du mur et se dirige vers lui
    if((this->position.x > dimensions_aquarium.x - marge && this->vitesse.x > 0) ||
       (this->position.x < marge && this->vitesse.x < 0)){
        mur_detecte = true;
        this->vitesse.x*=-1;
    }
    if((this->position.y > dimensions_aquarium.y - marge && this->vitesse.y > 0) ||
       (this->position.y < marge && this->vitesse.y < 0)){
        mur_detecte = true;
        this->vitesse.y*=-1;
    }
    if((this->position.z > dimensions_aquarium.z - marge && this->vitesse.z > 0) ||
       (this->position.z < marge && this->vitesse.z < 0)){
        mur_detecte = true;
        this->vitesse.z*=-1;
    }
    this->vitesse = glm::normalize(this->vitesse);
    return mur_detecte;
}

bool Poisson::eviter_poisson(std::vector<Poisson> poissons, glm::vec3 dimensions_aquarium){
    float dist_min = 2*glm::length(dimensions_aquarium);
    Poisson poisson_le_plus_proche = poissons[0];
    for(Poisson poisson : poissons){
        if(*this!=poisson){
            float d = this->distance(poisson);
            if(d<dist_min){
                dist_min = d;
                poisson_le_plus_proche = poisson;
            }
        }
    }
    bool evitement=dist_min<Poisson::close_range;
    if(evitement){
        glm::vec3 d_pos = this->position-poisson_le_plus_proche.position;
        d_pos = glm::normalize(d_pos);
        d_pos/=4.;
        this->vitesse+=d_pos;
        this->vitesse = glm::normalize(this->vitesse);
    }
    return evitement;
}

void Poisson::aligner(std::vector<Poisson> poissons){
    glm::vec3 dv = this->vitesse;
    int n = 1;
    for (Poisson poisson : poissons){
        if(poisson!=*this){
            float d = this->distance(poisson);
            if(d>Poisson::close_range && d<Poisson::far_range){
                dv+=poisson.vitesse;
                n+=1;
            }
        }
    }
    dv/=n;
    this->vitesse=glm::normalize(dv);
}

// rayon du cône à la hauteur y (0 au-dessus du sommet)
static float rayon_a_hauteur(const Obstacle& o, float y)
{
    float t = (y - o.base.y) / o.hauteur;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) return 0.0f;
    return o.rayon * (1.0f - t);
}

// vrai si pos est à l'intérieur d'un obstacle
bool Poisson::dans_obstacle(glm::vec3 pos, const std::vector<Obstacle>& obstacles){
    for (const Obstacle& o : obstacles){
        float dist = glm::length(glm::vec2(pos.x - o.base.x, pos.z - o.base.z));
        if (pos.y < o.base.y + o.hauteur && dist < rayon_a_hauteur(o, pos.y)) return true;
    }
    return false;
}

// éloigne le poisson des obstacles proches (priorité après les murs)
bool Poisson::eviter_obstacles(const std::vector<Obstacle>& obstacles){
    float marge = this->taille_corps + 1.0f;   // distance de sécurité
    bool evitement = false;
    for (const Obstacle& o : obstacles){
        if (this->position.y > o.base.y + o.hauteur + marge) continue;   // au-dessus de l'obstacle
        glm::vec2 d(this->position.x - o.base.x, this->position.z - o.base.z);
        float dist = glm::length(d);
        if (dist < rayon_a_hauteur(o, this->position.y) + marge){
            // fuite horizontale, avec un léger mouvement vers le haut
            glm::vec3 fuite = (dist > 0.0001f) ? glm::vec3(d.x, 0.0f, d.y) / dist : glm::vec3(1.0f, 0.0f, 0.0f);
            this->vitesse = glm::normalize(this->vitesse + 0.7f * fuite + glm::vec3(0.0f, 0.15f, 0.0f));
            evitement = true;
        }
    }
    return evitement;
}

void Poisson::deplacement(std::vector<Poisson> poissons, glm::vec3 dimensions_aquarium, const std::vector<Obstacle>& obstacles){
    if(!this->eviter_mur(dimensions_aquarium)){
        if(!this->eviter_obstacles(obstacles)){
            if(!this->eviter_poisson(poissons, dimensions_aquarium)){
                this->aligner(poissons);
            }
        }
    }
    glm::vec3 ancienne = this->position;
    this->bouger();
    // si le pas fait entrer dans un obstacle, on l'annule et on fait tourner le poisson
    if (this->dans_obstacle(this->position, obstacles) && !this->dans_obstacle(ancienne, obstacles)){
        this->position = ancienne;
        this->vitesse = glm::normalize(glm::vec3(-this->vitesse.x, this->vitesse.y + 0.3f, -this->vitesse.z));
    }
}

std::string Poisson::to_string(){
    std::string s="Position : ";
    s+=std::to_string(position.x)+";"+std::to_string(position.y)+";"+std::to_string(position.z)+"\nVitesse : ";
    s+=std::to_string(vitesse.x)+";"+std::to_string(vitesse.y)+";"+std::to_string(vitesse.z);
    return s;
}

glm::vec3 Poisson::get_position(){
    return this->position;
}

glm::vec3 Poisson::get_vitesse(){
    return this->vitesse;
}

float Poisson::get_pas(){
    return this->pas;
}
