#ifndef _IO_HPP
#define _IO_HPP

#include <unordered_map>

struct filevalues {
    float    x_position;
    float    y_position;
    float    mass;
    float    x_velocity;
    float    y_velocity;
};

void read_file(char *input_filename, std::unordered_map<int, struct filevalues> *particles);

#endif
