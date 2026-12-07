#ifndef _IO_HPP
#define _IO_HPP

#include <vector>

struct particleValues {
    int      index;
    float    x_position;
    float    y_position;
    float    mass;
    float    x_velocity;
    float    y_velocity;
};

void read_file(char *input_filename, std::vector<struct particleValues> *particles);

#endif
