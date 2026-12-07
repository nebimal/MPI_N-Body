#include "barnes.hpp"

// Helper function to see if particle's position is in the box's bound.
static bool inBox(const Node* node, const particleValues& particle) {
    float max_x = node->min_x + node->side_length;
    float max_y = node->min_y + node->side_length;
    bool in_x = particle.x_position >= node->min_x &&
                (particle.x_position < max_x || max_x == 4.0f);
    bool in_y = particle.y_position >= node->min_y &&
                (particle.y_position < max_y || max_y == 4.0f);
    return in_x && in_y;
}

// Add a particle to a node's total mass and center of mass.
static void updateMass(Node* node, const particleValues& p) {
    float total = node->totalMass + p.mass;
    node->com_x = (node->com_x * node->totalMass + p.x_position * p.mass) / total;
    node->com_y = (node->com_y * node->totalMass + p.y_position * p.mass) / total;
    node->totalMass  = total;
    node->count++;
}

static void createChildren(Node* node) {
    float half  = node->side_length / 2.0f;
    float mid_x = node->min_x + half;
    float mid_y = node->min_y + half;
    node->children[0].reset(new Node{node->min_x, mid_y,       half}); // top-left
    node->children[1].reset(new Node{mid_x,       mid_y,       half}); // top-right
    node->children[2].reset(new Node{node->min_x, node->min_y, half}); // bottom-left
    node->children[3].reset(new Node{mid_x,       node->min_y, half}); // bottom-right
}

// Step 1: Building the Tree
void insertParticle(const particleValues& particle, Node* node,
                    const std::vector<particleValues>& particles)  {
    

    // If lost particle or particle's position is NOT in the box bound, return
    if (particle.mass == -1 || !inBox(node, particle)) {
        return;
    }
    updateMass(node, particle);

    // If Internal Node (has child nodes), try inserting in every child node (only the right one accepts it).
    if (node->isInternal()) {
        for (auto& child : node->children)
            insertParticle(particle, child.get(), particles);
        return;
    }

    // If Node has no particles or is too small to split, assign it here
    if (node->partical_index.empty() || node->side_length < 1e-6f) {
        node->partical_index.push_back(particle.index);
        return;
    }

    // External node that already has a particle: subdivide,
    // then push the existing particle and the new one down
    createChildren(node);
    const particleValues& existing = particles[node->partical_index[0]];
    node->partical_index.clear();

    for (auto& child : node->children) {
        insertParticle(existing, child.get(), particles);
    }
    for (auto& child : node->children) {
        insertParticle(particle, child.get(), particles);
    }
}

std::unique_ptr<Node> buildTree(const std::vector<particleValues>& particles) {
    std::unique_ptr<Node> root(new Node{0, 0, 4});
    for (const particleValues& p : particles)
        insertParticle(p, root.get(), particles);
    return root;
}
