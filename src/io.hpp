#ifndef _IO_HPP
#define _IO_HPP

#include <vector>

struct particleValues {
    int       index;
    double    x_position;
    double    y_position;
    double    mass;
    double    x_velocity;
    double    y_velocity;
};

void read_file(char *input_filename, std::vector<struct particleValues> *particles);
void write_file(char *output_filename, const std::vector<struct particleValues> &particles);

#endif
