#ifndef _BARNES_HPP
#define _BARNES_HPP
#include "io.hpp"
#include <memory>
#include <vector>

// Domain of Square is (0, 0) - (4, 4)

/*************************************************
 *     Original tree (one new Node per node)     *
 ************************************************/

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
void updateParticle(particleValues& p, double fx, double fy, double dt);

/***********************************************
 *     Flat tree (all nodes in one vector)     * 
 **********************************************/
// Nodes are stored in one std::vector that is reused every step, so nodes
// don't have to be allocated over and over. A node's 4 children sit next to
// each other in the vector, starting at first_child:
//   [first_child + 0][first_child + 1]
//   [first_child + 2][first_child + 3]

struct FlatNode {
    double  min_x;
    double  min_y;
    double  side_length;
    double  totalMass;
    double  com_x;          // Center Mass
    double  com_y;
    int     count;          // Particles in the Subtree.
    int     first_child;    // Index of first child, -1 if no children
    int     particle;       // Particle in this leaf, -1 if none
};

struct FlatTree {
    std::vector<FlatNode> nodes;  // nodes[0] is the root
    std::vector<int>      next;   // next[i] = another particle in the same leaf
                                  // as particle i (only when particles are at
                                  // the same spot), -1 if none
};

void buildFlatTree(FlatTree& tree, const std::vector<particleValues>& particles);
void calculateForceFlat(const particleValues& particle, const FlatTree& tree, int n, const std::vector<particleValues>& particles, double theta, double& fx, double& fy);

#endif
