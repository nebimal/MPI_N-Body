#ifndef _ARGPARSE_HPP
#define _ARGPARSE_HPP

struct options_t {
    char     *inputfilename;
    char     *outputfilename;
    int       steps;
    double    theta;
    double    dt;
    bool      flag;
};


void get_opts(int argc, char **argv, struct options_t *opts);
#endif
