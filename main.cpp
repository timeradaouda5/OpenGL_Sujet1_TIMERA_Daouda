#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "glm/glm.hpp"
#include "glm/gtx/transform.hpp"

#include "vertexbuffer.h"
#include "vertexarray.h"
#include "shader.h"
#include "renderer.h"
#include "object.h"
#include "camera.h"
#include "navigationcontrols.h"
#include "suivipoissoncontrols.h"
#include "aquarium.h"
#include "poisson_mesh.h"
#include "decor_realiste.h"

using namespace std;

const int   NB_POISSONS    = 40;
const int   NB_PREDATEURS  = 3;
const float LARGEUR        = 100.0f;  // taille de l'aquarium
const float HAUTEUR        = 60.0f;
const float PROFONDEUR     = 50.0f;
const float TAILLE_POISSON    = 1.5f;
const float TAILLE_PREDATEUR  = 2.5f;
const int   NB_ALGUES      = 30;
const int   NB_ROCHERS     = 8;
const float PI             = 3.14159265f;

// Nombre aléatoire entre min et max.
float nombreAuHasard(float min, float max)
{
    return min + (max - min) * ((float) rand() / RAND_MAX);
}

// Angles (x, y, z) qui orientent le poisson
glm::vec3 calculerAngles(glm::vec3 vitesse)
{
    // rotation autour de y (gauche / droite)
    float angleHorizontal = atan2(-vitesse.z, vitesse.x);

    // rotation autour de z (monter / descendre)
    float angleVertical = asin(glm::clamp(vitesse.y, -1.0f, 1.0f));

    return glm::vec3(0.0f, angleHorizontal, angleVertical);
}

// Dessine un objet avec la position
void dessiner(Object &objet, glm::vec3 position, glm::vec3 rotation, glm::vec3 taille,
              Camera &camera, Shader &shader, VertexArray &va, Renderer &renderer)
{
    // position, rotation et taille de l'objet
    objet.position = position;
    objet.rotationAngles = rotation;
    objet.scale = taille;

    // MVP = projection * vue * modèle (le modèle change pour chaque objet)
    glm::mat4 mvp = camera.getProjectionMatrix() * camera.getViewMatrix() * objet.getModelMatrix();

    shader.setUniformMat4f("MVP", mvp);
    renderer.Draw(va, objet, shader);
}

// Rocher : pyramide à base carrée
vector<glm::vec3> creerRocher()
{
    vector<glm::vec3> sommets;
    glm::vec3 pointe(0.0f, 1.0f, 0.0f);
    sommets.push_back(glm::vec3(-0.5f, 0.0f,  0.5f)); sommets.push_back(glm::vec3( 0.5f, 0.0f,  0.5f)); sommets.push_back(pointe);
    sommets.push_back(glm::vec3( 0.5f, 0.0f,  0.5f)); sommets.push_back(glm::vec3( 0.5f, 0.0f, -0.5f)); sommets.push_back(pointe);
    sommets.push_back(glm::vec3( 0.5f, 0.0f, -0.5f)); sommets.push_back(glm::vec3(-0.5f, 0.0f, -0.5f)); sommets.push_back(pointe);
    sommets.push_back(glm::vec3(-0.5f, 0.0f, -0.5f)); sommets.push_back(glm::vec3(-0.5f, 0.0f,  0.5f)); sommets.push_back(pointe);
    return sommets;
}

vector<glm::vec2> creerRocherUV()
{
    vector<glm::vec2> uv;
    for (int face = 0; face < 4; face++) {
        uv.push_back(glm::vec2(0.0f, 0.0f));
        uv.push_back(glm::vec2(1.0f, 0.0f));
        uv.push_back(glm::vec2(0.5f, 1.0f));
    }
    return uv;
}

int main()
{

    string path = PROJECT_DIR;

    srand((unsigned int) time(NULL));

    if (!glfwInit()) {
        fprintf(stderr, "Impossible d'initialiser GLFW\n");
        return -1;
    }
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    int width = 600;
    int height = 600;
    GLFWmonitor* ecran = glfwGetPrimaryMonitor();
    glfwGetMonitorWorkarea(ecran, nullptr, nullptr, &width, &height);   // taille de l'écran utilisable

    GLFWwindow* window = glfwCreateWindow(width, height, "Aquarium", NULL, NULL);
    if (window == NULL) {
        fprintf(stderr, "Impossible de créer la fenêtre\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);              // synchronisation verticale


    glewExperimental = true;
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "Impossible d'initialiser GLEW\n");
        return -1;
    }

    // Rendu
    Renderer renderer;

    Shader shader(path + "/shaders/SimpleVertexShader.vertexshader",
                  path + "/shaders/SimpleFragmentShader.fragmentshader");
    shader.Bind();

    VertexArray va;
    va.Bind();

    // Caméra et contrôles
    Camera camera(width, height);
    // départ : devant l'aquarium, vers -z
    camera.position = glm::vec3(LARGEUR / 2, HAUTEUR / 2, PROFONDEUR + 90.0f);
    camera.horizontalAngle = PI;
    camera.verticalAngle = 0.0f;

    NavigationControls controlesClassiques(window, &camera);   // souris + flèches
    controlesClassiques.setSpeed(30.0f);                       // scène grande : déplacement rapide
    SuiviPoissonControls controlesSuivi(window, &camera);      // suit un poisson
    Controls* controles = &controlesClassiques;                // contrôle actif

    // Objets
    // plan
    vector<glm::vec3> plan;
    plan.push_back(glm::vec3(-0.5f, -0.5f, 0.0f));
    plan.push_back(glm::vec3( 0.5f, -0.5f, 0.0f));
    plan.push_back(glm::vec3( 0.5f,  0.5f, 0.0f));
    plan.push_back(glm::vec3(-0.5f, -0.5f, 0.0f));
    plan.push_back(glm::vec3( 0.5f,  0.5f, 0.0f));
    plan.push_back(glm::vec3(-0.5f,  0.5f, 0.0f));

    vector<glm::vec2> planUV;
    planUV.push_back(glm::vec2(0.0f, 0.0f));
    planUV.push_back(glm::vec2(1.0f, 0.0f));
    planUV.push_back(glm::vec2(1.0f, 1.0f));
    planUV.push_back(glm::vec2(0.0f, 0.0f));
    planUV.push_back(glm::vec2(1.0f, 1.0f));
    planUV.push_back(glm::vec2(0.0f, 1.0f));

    Object mur(plan, planUV, path + "/textures/texture.jpg");        // mur du fond
    Object sol(plan, planUV, path + "/textures/marbre.png");         // sol
    Object eau(plan, planUV, path + "/textures/eau.jpg");            // surface de l'eau

    // algue
    vector<glm::vec3> algueSommets;
    vector<glm::vec2> algueUV;
    realiste::creerAlgue(algueSommets, algueUV);
    Object algue(algueSommets, algueUV, path + "/textures/algue_realiste.png");
    Object rocher(creerRocher(), creerRocherUV(), path + "/textures/roche.jpg");
    // poisson : même maillage pour les poissons et les prédateurs, textures différentes
    vector<glm::vec3> poissonSommets;
    vector<glm::vec2> poissonUV;
    realiste::creerPoisson(poissonSommets, poissonUV);
    Object poisson(poissonSommets, poissonUV, path + "/textures/poisson_realiste.png");        // poisson clown
    Object predateur(poissonSommets, poissonUV, path + "/textures/predateur_realiste.png");    // prédateur argenté
    Object fond(plan, planUV, path + "/textures/fond_salon.jpg");     // décor derrière l'aquarium,

    // Verre (côtés gauche et droit), grille et cadre
    Object verre(plan, planUV, path + "/textures/verre.png");          // vitre transparente


    vector<glm::vec3> grilleSommets;
    vector<glm::vec2> grilleUV;
    int nbBarresL = (int) std::round(PROFONDEUR / 10.0f);
    int nbBarresH = (int) std::round(HAUTEUR / 10.0f);
    for (int k = 0; k <= nbBarresL; k++) {
        float x = -PROFONDEUR / 2 + PROFONDEUR * k / nbBarresL;
        realiste::boite(grilleSommets, grilleUV, glm::vec3(x - 0.2f, -HAUTEUR / 2, -0.15f), glm::vec3(x + 0.2f, HAUTEUR / 2, 0.15f));
    }
    for (int k = 0; k <= nbBarresH; k++) {
        float y = -HAUTEUR / 2 + HAUTEUR * k / nbBarresH;
        realiste::boite(grilleSommets, grilleUV, glm::vec3(-PROFONDEUR / 2, y - 0.2f, -0.15f), glm::vec3(PROFONDEUR / 2, y + 0.2f, 0.15f));
    }
    Object grille(grilleSommets, grilleUV, path + "/textures/grille.png");


    vector<glm::vec3> cadreSommets;
    vector<glm::vec2> cadreUV;
    float e = 0.6f;
    for (int a = 0; a < 2; a++) {
        for (int b = 0; b < 2; b++) {
            float y = a * HAUTEUR, z = b * PROFONDEUR, x = a * LARGEUR;
            realiste::boite(cadreSommets, cadreUV, glm::vec3(-e, y - e, z - e), glm::vec3(LARGEUR + e, y + e, z + e));
            realiste::boite(cadreSommets, cadreUV, glm::vec3(x - e, -e, z - e), glm::vec3(x + e, HAUTEUR + e, z + e));
            realiste::boite(cadreSommets, cadreUV, glm::vec3(x - e, y - e, -e), glm::vec3(x + e, y + e, PROFONDEUR + e));
        }
    }
    Object cadre(cadreSommets, cadreUV, path + "/textures/cadre.png");

    // Décor : positions des algues et des rochers (tirées une seule fois)
    vector<glm::vec3> positionsAlgues;
    vector<float> hauteursAlgues;
    vector<float> anglesAlgues;
    for (int i = 0; i < NB_ALGUES; i++) {
        positionsAlgues.push_back(glm::vec3(nombreAuHasard(3, LARGEUR - 3), 0.0f, nombreAuHasard(3, PROFONDEUR - 3)));
        hauteursAlgues.push_back(nombreAuHasard(8, 25));
        anglesAlgues.push_back(nombreAuHasard(0, PI));
    }

    vector<glm::vec3> positionsRochers;
    vector<float> taillesRochers;
    vector<float> anglesRochers;
    for (int i = 0; i < NB_ROCHERS; i++) {
        positionsRochers.push_back(glm::vec3(nombreAuHasard(5, LARGEUR - 5), 0.0f, nombreAuHasard(5, PROFONDEUR - 5)));
        taillesRochers.push_back(nombreAuHasard(5, 12));
        anglesRochers.push_back(nombreAuHasard(0, PI));
    }

    // Aquarium (poissons et prédateurs)
    Aquarium aquarium(NB_POISSONS, glm::vec3(LARGEUR, HAUTEUR, PROFONDEUR), NB_PREDATEURS);

    // Algues et rochers = obstacles
    for (int i = 0; i < NB_ALGUES; i++) {
        aquarium.ajouter_obstacle(positionsAlgues[i], 2.8f, hauteursAlgues[i]);
    }
    for (int i = 0; i < NB_ROCHERS; i++) {
        aquarium.ajouter_obstacle(positionsRochers[i], 0.6f * taillesRochers[i], taillesRochers[i]);
    }

    // Réglages OpenGL
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);
    glClearColor(0.0f, 0.0f, 0.4f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);   // transparence (verre)


    float tempsPrecedent = glfwGetTime();
    float derniereMiseAJour = 0.0f;

    bool modeSuivi = false;             // true = la caméra suit un poisson
    int indexSuivi = 0;                 // numéro du poisson suivi dans la liste
    int nbPoissonsAvant = NB_POISSONS;  // pour savoir si un poisson a été mangé

    // pour restaurer la caméra en quittant le mode suivi
    glm::vec3 positionSauvee(0.0f);
    float angleHSauve = 0.0f;
    float angleVSauve = 0.0f;

    // détection de l'appui (et pas de la touche maintenue)
    bool ctrlEtaitAppuye = false;
    bool nEtaitAppuye = false;

    while (glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS && !glfwWindowShouldClose(window)) {

        float tempsActuel = glfwGetTime();
        float deltaTime = tempsActuel - tempsPrecedent;   // temps écoulé depuis la dernière image
        tempsPrecedent = tempsActuel;

        // Simulation (60 pas par seconde au maximum)
        if (tempsActuel - derniereMiseAJour >= 1.0f / 60.0f) {
            aquarium.update();
            derniereMiseAJour = tempsActuel;
        }


        vector<Poisson> poissons = aquarium.get_poissons();
        vector<Predateur> predateurs = aquarium.get_predateurs();

        // Ctrl : changer de mode
        bool ctrlAppuye = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS
                       || glfwGetKey(window, GLFW_KEY_RIGHT_CONTROL) == GLFW_PRESS;
        if (ctrlAppuye && !ctrlEtaitAppuye && !modeSuivi && !poissons.empty()) {
            modeSuivi = true;
            positionSauvee = camera.position;
            angleHSauve = camera.horizontalAngle;
            angleVSauve = camera.verticalAngle;
            indexSuivi = rand() % poissons.size();   // un poisson au hasard
            controles = &controlesSuivi;
            cout << "Mode suivi : poisson numero " << indexSuivi << endl;
        }
        else if (ctrlAppuye && !ctrlEtaitAppuye && modeSuivi) {
            modeSuivi = false;
            camera.position = positionSauvee;
            camera.horizontalAngle = angleHSauve;
            camera.verticalAngle = angleVSauve;
            controles = &controlesClassiques;
            cout << "Mode classique" << endl;
        }
        ctrlEtaitAppuye = ctrlAppuye;

        // N : changer de poisson suivi
        bool nAppuye = glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS;
        if (nAppuye && !nEtaitAppuye && modeSuivi && !poissons.empty()) {
            indexSuivi = rand() % poissons.size();
            cout << "Nouveau poisson suivi : numero " << indexSuivi << endl;
        }
        nEtaitAppuye = nAppuye;

        // poisson mangé : on en choisit un autre
        if (modeSuivi && (int) poissons.size() != nbPoissonsAvant) {
            if (poissons.empty()) {
                // plus de poisson : retour au mode classique
                modeSuivi = false;
                camera.position = positionSauvee;
                camera.horizontalAngle = angleHSauve;
                camera.verticalAngle = angleVSauve;
                controles = &controlesClassiques;
            } else {
                indexSuivi = rand() % poissons.size();
                cout << "Un poisson a ete mange : on suit le poisson numero " << indexSuivi << endl;
            }
        }
        nbPoissonsAvant = poissons.size();

        // Caméra
        if (modeSuivi) {
            controlesSuivi.setCible(poissons[indexSuivi].get_position(), poissons[indexSuivi].get_vitesse());
        }
        controles->update(deltaTime, &shader);        // met à jour la caméra
        camera.computeMatrices(width, height);        // matrices vue et projection

        // Dessin
        renderer.Clear();

        // fond d'écran
        glDisable(GL_DEPTH_TEST);
        shader.setUniformMat4f("MVP", glm::scale(glm::mat4(1.0f), glm::vec3(2.0f, 2.0f, 1.0f)));
        renderer.Draw(va, fond, shader);
        glEnable(GL_DEPTH_TEST);

        // temps pour les animations ; pas de transparence par défaut
        shader.setUniform1f("temps", (float) glfwGetTime());
        shader.setUniform1f("alpha", 1.0f);
        shader.setUniform1f("balancement", 0.0f);
        shader.setUniform1f("nage", 0.0f);
        shader.setUniform1f("phase", 0.0f);

        // Sol et mur du fond
        dessiner(sol, glm::vec3(LARGEUR / 2, 0, PROFONDEUR / 2), glm::vec3(-PI / 2, 0, 0),
                 glm::vec3(LARGEUR, PROFONDEUR, 1), camera, shader, va, renderer);                 // sol
        dessiner(mur, glm::vec3(LARGEUR / 2, HAUTEUR / 2, 0), glm::vec3(0, 0, 0),
                 glm::vec3(LARGEUR, HAUTEUR, 1), camera, shader, va, renderer);                    // fond

        // cadre
        dessiner(cadre, glm::vec3(0), glm::vec3(0), glm::vec3(1), camera, shader, va, renderer);

        // surface de l'eau
        dessiner(eau, glm::vec3(LARGEUR / 2, HAUTEUR, PROFONDEUR / 2), glm::vec3(-PI / 2, 0, 0),
                 glm::vec3(LARGEUR, PROFONDEUR, 1), camera, shader, va, renderer);

        // rochers
        for (int i = 0; i < NB_ROCHERS; i++) {
            float t = taillesRochers[i];
            dessiner(rocher, positionsRochers[i], glm::vec3(0, anglesRochers[i], 0),
                     glm::vec3(t, t, t), camera, shader, va, renderer);
        }

        // algues
        shader.setUniform1f("balancement", 0.6f);
        for (int i = 0; i < NB_ALGUES; i++) {
            shader.setUniform1f("phase", i * 1.7f);        // décalage propre à chaque algue
            dessiner(algue, positionsAlgues[i], glm::vec3(0, anglesAlgues[i], 0),
                     glm::vec3(2.5f, hauteursAlgues[i], 2.5f), camera, shader, va, renderer);
        }
        shader.setUniform1f("balancement", 0.0f);

        // poissons
        for (int i = 0; i < (int) poissons.size(); i++) {
            if (modeSuivi && i == indexSuivi) {
                continue;   // la caméra est dans ce poisson
            }
            shader.setUniform1f("nage", 0.12f);            // ondulation de la queue
            shader.setUniform1f("phase", i * 0.9f);        // décalage propre à chaque poisson
            dessiner(poisson, poissons[i].get_position(), calculerAngles(poissons[i].get_vitesse()),
                     glm::vec3(TAILLE_POISSON), camera, shader, va, renderer);
        }

        // prédateurs : autre texture, plus gros
        for (int i = 0; i < (int) predateurs.size(); i++) {
            shader.setUniform1f("nage", 0.08f);            // ondule moins
            shader.setUniform1f("phase", 40.0f + i * 1.3f);
            dessiner(predateur, predateurs[i].get_position(), calculerAngles(predateurs[i].get_vitesse()),
                     glm::vec3(TAILLE_PREDATEUR), camera, shader, va, renderer);
        }
        shader.setUniform1f("nage", 0.0f);

        // verre
        glEnable(GL_BLEND);
        glDepthMask(GL_FALSE);
        shader.setUniform1f("alpha", 0.16f);
        dessiner(verre, glm::vec3(0, HAUTEUR / 2, PROFONDEUR / 2), glm::vec3(0, PI / 2, 0),
                 glm::vec3(PROFONDEUR, HAUTEUR, 1), camera, shader, va, renderer);
        dessiner(verre, glm::vec3(LARGEUR, HAUTEUR / 2, PROFONDEUR / 2), glm::vec3(0, PI / 2, 0),
                 glm::vec3(PROFONDEUR, HAUTEUR, 1), camera, shader, va, renderer);
        shader.setUniform1f("alpha", 0.85f);
        dessiner(grille, glm::vec3(0, HAUTEUR / 2, PROFONDEUR / 2), glm::vec3(0, PI / 2, 0),
                 glm::vec3(1), camera, shader, va, renderer);
        dessiner(grille, glm::vec3(LARGEUR, HAUTEUR / 2, PROFONDEUR / 2), glm::vec3(0, PI / 2, 0),
                 glm::vec3(1), camera, shader, va, renderer);
        shader.setUniform1f("alpha", 1.0f);
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);

        // affichage et événements
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
