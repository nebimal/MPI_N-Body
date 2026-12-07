#ifndef _BARNES_HPP
#define _BARNES_HPP
#include "io.hpp"
#include <memory>
#include <vector>

// Domain of Square is (0, 0) - (4, 4)
struct Node {
    double                   min_x; // min_x < x < min_x + side_length
    double                   min_y; // min_y < y < min_y + side_length
    double                   side_length;
    std::vector<int>         partical_index;
    std::unique_ptr<Node>    children[4];
    // [0][1]
    // [2][3]

    double                   totalMass;
    double                   com_x; // Center Mass 
    double                   com_y;
    int                      count; // Particles in the Subtree.
    bool isInternal() const  { return children[0] != nullptr; }


};

void insertParticle(const particleValues& particle, Node* node, const std::vector<particleValues>& particles);
std::unique_ptr<Node> buildTree(const std::vector<particleValues>& particles);
void calculateForce(const particleValues& particle, const Node* node, const std::vector<particleValues>& particles, double theta, double& fx, double& fy);
void calculateForce(const particleValues& particle, const Node* node, const std::vector<particleValues>& particles, double theta, double& fx, double& fy);
void updateParticle(particleValues& p, double fx, double fy, double dt);
#endif
