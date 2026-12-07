#ifndef _BARNES_HPP
#define _BARNES_HPP
#include "io.hpp"
#include <memory>
#include <vector>

// Domain of Square is (0, 0) - (4, 4)
struct Node {
    float                    min_x; // min_x < x < min_x + side_length
    float                    min_y; // min_y < y < min_y + side_length
    float                    side_length;
    std::vector<int>         partical_index;
    std::unique_ptr<Node>    children[4];
    // [0][1]
    // [2][3]

    float                    totalMass;
    float                    com_x; // Center Mass 
    float                    com_y;
    int                      count; // Particles in the Subtree.
    bool isInternal() const  { return children[0] != nullptr; }


};

void insertParticle(const particleValues& particle, Node* node, const std::vector<particleValues>& particles);
std::unique_ptr<Node> buildTree(const std::vector<particleValues>& particles);

#endif
