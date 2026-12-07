#include "io.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

void read_file(char *input_filename, std::vector<struct particleValues> *particles)
{
    std::ifstream in(input_filename);

    if (!in) {
        std::cerr << "Error opening file" << std::endl;
        exit(1);
    }

    std::string line;
    std::getline(in, line);
    int num_points = std::stoi(line);
    struct particleValues val;

    particles->clear();
    particles->reserve(num_points);
    
    for (int i = 0; i < num_points; ++i) {
        std::getline(in, line);
        std::istringstream row(line);

        int index;
        row >> index;
        val.index = index;

        float x_p;
        row >> x_p;
        val.x_position = x_p;

        float y_p;
        row >> y_p;
        val.y_position = y_p;

        float mass;
        row >> mass;
        val.mass = mass;

        float x_v;
        row >> x_v;
        val.x_velocity = x_v;

        float y_v;
        row >> y_v;
        val.y_velocity = y_v;

        particles->push_back(val);

    }
}