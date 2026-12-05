#ifndef DECOR_REALISTE_H
#define DECOR_REALISTE_H


#include <vector>
#include <cmath>
#include <glm/glm.hpp>

namespace realiste {

const float PI_ = 3.14159265f;

// Ajout d'un triangle ou d'un quadrilatère à une liste de sommets
inline void triangle(std::vector<glm::vec3>& v, std::vector<glm::vec2>& uv,
                     glm::vec3 a, glm::vec3 b, glm::vec3 c,
                     glm::vec2 ua, glm::vec2 ub, glm::vec2 uc)
{
    v.push_back(a);  v.push_back(b);  v.push_back(c);
    uv.push_back(ua); uv.push_back(ub); uv.push_back(uc);
}

inline void quad(std::vector<glm::vec3>& v, std::vector<glm::vec2>& uv,
                 glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d,
                 glm::vec2 ua, glm::vec2 ub, glm::vec2 uc, glm::vec2 ud)
{
    triangle(v, uv, a, b, c, ua, ub, uc);
    triangle(v, uv, a, c, d, ua, uc, ud);
}

// Boîte entre deux coins (cadre et barres de la grille)
inline void boite(std::vector<glm::vec3>& v, std::vector<glm::vec2>& uv, glm::vec3 mn, glm::vec3 mx)
{
    glm::vec3 p[8] = {
        {mn.x, mn.y, mn.z}, {mx.x, mn.y, mn.z}, {mx.x, mx.y, mn.z}, {mn.x, mx.y, mn.z},
        {mn.x, mn.y, mx.z}, {mx.x, mn.y, mx.z}, {mx.x, mx.y, mx.z}, {mn.x, mx.y, mx.z}};
    int faces[6][4] = {{0,1,2,3}, {5,4,7,6}, {4,0,3,7}, {1,5,6,2}, {3,2,6,7}, {4,5,1,0}};
    for (int f = 0; f < 6; f++) {
        quad(v, uv, p[faces[f][0]], p[faces[f][1]], p[faces[f][2]], p[faces[f][3]],
             glm::vec2(0,0), glm::vec2(1,0), glm::vec2(1,1), glm::vec2(0,1));
    }
}

// Poisson

inline float profilCorps(float t)
{
    float p = std::pow(std::sin(PI_ * std::pow(t, 1.36f)), 0.7f);
    return p;
}
inline float rayonY(float t) { return std::fmax(0.07f, 0.95f * profilCorps(t)); }   // hauteur du corps
inline float rayonZ(float t) { return std::fmax(0.05f, 0.48f * profilCorps(t)); }   // largeur du corps
inline float xCorps(float t) { return -0.3f + 2.3f * t; }                          // t = 0 : queue, t = 1 : nez


inline void creerPoisson(std::vector<glm::vec3>& v, std::vector<glm::vec2>& uv)
{
    const int ANNEAUX = 24;
    const int COTES   = 20;

    // corps
    for (int i = 0; i < ANNEAUX; i++) {
        float t0 = (float) i / ANNEAUX, t1 = (float) (i + 1) / ANNEAUX;
        for (int j = 0; j < COTES; j++) {
            float a0 = 2 * PI_ * j / COTES, a1 = 2 * PI_ * (j + 1) / COTES;

            glm::vec3 p00(xCorps(t0), rayonY(t0) * std::cos(a0), rayonZ(t0) * std::sin(a0));
            glm::vec3 p10(xCorps(t1), rayonY(t1) * std::cos(a0), rayonZ(t1) * std::sin(a0));
            glm::vec3 p11(xCorps(t1), rayonY(t1) * std::cos(a1), rayonZ(t1) * std::sin(a1));
            glm::vec3 p01(xCorps(t0), rayonY(t0) * std::cos(a1), rayonZ(t0) * std::sin(a1));
            glm::vec2 u00(0.2f + 0.8f * t0, (float) j / COTES),       u10(0.2f + 0.8f * t1, (float) j / COTES);
            glm::vec2 u11(0.2f + 0.8f * t1, (float) (j + 1) / COTES), u01(0.2f + 0.8f * t0, (float) (j + 1) / COTES);
            triangle(v, uv, p00, p10, p11, u00, u10, u11);
            triangle(v, uv, p00, p11, p01, u00, u11, u01);
        }
    }


    auto nageoire = [&](glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec2 ua, glm::vec2 ub, glm::vec2 uc) {
        triangle(v, uv, a, b, c, ua, ub, uc);
        triangle(v, uv, a, c, b, ua, uc, ub);
    };

    // queue
    glm::vec3 R1(-0.3f,  0.12f, 0), R2(-0.3f, -0.12f, 0);
    glm::vec3 T1(-1.2f,  0.85f, 0), T2(-1.2f, -0.85f, 0);
    glm::vec3 N (-0.9f,  0.00f, 0);
    nageoire(R1, T1, N,  glm::vec2(0.19f, 0.57f), glm::vec2(0.01f, 0.95f), glm::vec2(0.07f, 0.50f));
    nageoire(R2, N,  T2, glm::vec2(0.19f, 0.43f), glm::vec2(0.07f, 0.50f), glm::vec2(0.01f, 0.05f));
    nageoire(R1, N,  R2, glm::vec2(0.19f, 0.57f), glm::vec2(0.07f, 0.50f), glm::vec2(0.19f, 0.43f));

    // nageoire dorsale
    float tb0 = (0.10f + 0.3f) / 2.3f, tbm = (0.70f + 0.3f) / 2.3f, tb1 = (1.30f + 0.3f) / 2.3f;
    glm::vec3 B0(0.10f, rayonY(tb0) * 0.92f, 0), Bm(0.70f, rayonY(tbm) * 0.92f, 0), B1(1.30f, rayonY(tb1) * 0.92f, 0);
    glm::vec3 A (0.35f, 1.20f, 0), A2(1.00f, 1.05f, 0);
    nageoire(B0, A,  Bm, glm::vec2(0.19f, 0.20f), glm::vec2(0.02f, 0.40f), glm::vec2(0.15f, 0.60f));
    nageoire(Bm, A,  A2, glm::vec2(0.15f, 0.60f), glm::vec2(0.02f, 0.40f), glm::vec2(0.03f, 0.80f));
    nageoire(Bm, A2, B1, glm::vec2(0.15f, 0.60f), glm::vec2(0.03f, 0.80f), glm::vec2(0.19f, 0.90f));

    // nageoires pectorales
    float tp = (1.30f + 0.3f) / 2.3f;
    for (int cote = -1; cote <= 1; cote += 2) {
        float s = (float) cote;
        glm::vec3 P0(1.35f, -0.15f, s * rayonZ(tp) * 0.95f);
        glm::vec3 P1(1.00f, -0.25f, s * rayonZ(tp) * 0.95f);
        glm::vec3 P2(0.70f, -0.62f, s * (rayonZ(tp) + 0.55f));
        nageoire(P0, P1, P2, glm::vec2(0.19f, 0.50f), glm::vec2(0.19f, 0.60f), glm::vec2(0.02f, 0.55f));
    }
}

// Algue
inline void creerAlgue(std::vector<glm::vec3>& v, std::vector<glm::vec2>& uv)
{
    const int SEGMENTS = 14;
    for (int feuille = 0; feuille < 3; feuille++) {
        float angle = feuille * PI_ / 3.0f + 0.3f;             // rotation de la feuille autour de y
        glm::vec3 lateral(std::cos(angle), 0.0f, std::sin(angle));
        glm::vec3 avant(-std::sin(angle), 0.0f, std::cos(angle));
        glm::vec3 pied = 0.35f * glm::vec3(std::cos(angle + 1.0f), 0, std::sin(angle + 1.0f));

        for (int i = 0; i < SEGMENTS; i++) {
            float h0 = (float) i / SEGMENTS, h1 = (float) (i + 1) / SEGMENTS;
            auto largeur = [&](float h) {
                return 1.15f * (1.0f - 0.80f * h) * (0.85f + 0.15f * std::sin(h * 17.0f + feuille));
            };
            auto centre = [&](float h) {
                return pied + avant * (0.30f * std::sin(h * 3.2f + feuille * 2.0f) * h) + glm::vec3(0, h, 0);
            };
            glm::vec3 c0 = centre(h0), c1 = centre(h1);
            float w0 = largeur(h0) * 0.5f, w1 = largeur(h1) * 0.5f;
            quad(v, uv,
                 c0 - lateral * w0, c0 + lateral * w0, c1 + lateral * w1, c1 - lateral * w1,
                 glm::vec2(0, h0), glm::vec2(1, h0), glm::vec2(1, h1), glm::vec2(0, h1));
        }
    }
}

}

#endif // DECOR_REALISTE_H
