#include "barnes.hpp"
#include <cmath>

const double G      = 0.0001;
const double RLIMIT = 0.03;


// Helper function to see if particle's position is in the box's bound.
static bool inBox(const Node* node, const particleValues& particle) {
    double max_x = node->min_x + node->side_length;
    double max_y = node->min_y + node->side_length;
    bool in_x = particle.x_position >= node->min_x &&
                (particle.x_position < max_x || max_x == 4.0f);
    bool in_y = particle.y_position >= node->min_y &&
                (particle.y_position < max_y || max_y == 4.0f);
    return in_x && in_y;
}

// Add a particle to a node's total mass and center of mass.
static void updateMass(Node* node, const particleValues& p) {
    double total = node->totalMass + p.mass;
    node->com_x = (node->com_x * node->totalMass + p.x_position * p.mass) / total;
    node->com_y = (node->com_y * node->totalMass + p.y_position * p.mass) / total;
    node->totalMass  = total;
    node->count++;
}

static void createChildren(Node* node) {
    double half  = node->side_length / 2.0f;
    double mid_x = node->min_x + half;
    double mid_y = node->min_y + half;
    node->children[0].reset(new Node{node->min_x, mid_y,       half}); // top-left
    node->children[1].reset(new Node{mid_x,       mid_y,       half}); // top-right
    node->children[2].reset(new Node{node->min_x, node->min_y, half}); // bottom-left
    node->children[3].reset(new Node{mid_x,       node->min_y, half}); // bottom-right
}

// Add the force from a mass m at (x, y) onto the particle.
static void addForce(double m, double x, double y, const particleValues& particle,
                     double& fx, double& fy) {
    double dx = x - particle.x_position;
    double dy = y - particle.y_position;
    double d  = std::sqrt(dx * dx + dy * dy);
    if (d == 0.0f) return;          // same position: no direction, no force
    if (d < RLIMIT) d = RLIMIT;     // avoid huge forces when too close
    double f = G * particle.mass * m / (d * d * d);
    fx += f * dx;
    fy += f * dy;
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

// Step 2: Computing the Force on One Particle
void calculateForce(const particleValues& particle, const Node* node,
                    const std::vector<particleValues>& particles,
                    double theta, double& fx, double& fy) {
    // Empty node: nothing to add
    if (node == nullptr || node->count == 0) return;

    // Leaf: direct calculation from the particle(s) in it, skipping itself
    if (!node->isInternal()) {
        for (int idx : node->partical_index) {
            if (idx == particle.index) continue;
            const particleValues& other = particles[idx];
            addForce(other.mass, other.x_position, other.y_position, particle, fx, fy);
        }
        return;
    }

    // Internal node: check the MAC
    double dx = node->com_x - particle.x_position;
    double dy = node->com_y - particle.y_position;
    double d  = std::sqrt(dx * dx + dy * dy);

    if (d > 0.0f && node->side_length / d < theta) {
        // Far enough: treat the whole node as one body at its center of mass
        addForce(node->totalMass, node->com_x, node->com_y, particle, fx, fy);
    } else {
        // Too close: go into the children
        for (auto& child : node->children)
            calculateForce(particle, child.get(), particles, theta, fx, fy);
    }
}

// Step 3: Updating Particles
void updateParticle(particleValues& p, double fx, double fy, double dt) {
    if (p.mass == -1) return;
    double ax = fx / p.mass;
    double ay = fy / p.mass;
    p.x_position += p.x_velocity * dt + 0.5f * ax * dt * dt;
    p.y_position += p.y_velocity * dt + 0.5f * ay * dt * dt;
    p.x_velocity += ax * dt;
    p.y_velocity += ay * dt;
    if (p.x_position <= 0 || p.x_position >= 4 ||
        p.y_position <= 0 || p.y_position >= 4)
        p.mass = -1;
}