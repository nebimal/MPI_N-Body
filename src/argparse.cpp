#include "argparse.hpp"
#include <getopt.h>
#include <stdlib.h>
#include <iostream>
#include <vector>


void get_opts(int argc,
              char **argv,
              struct options_t *opts)
{
    if (argc == 1)
    {
        std::cout << "Usage:" << std::endl;
        std::cout << "\t-i <string> Input Filename" << std::endl;
        std::cout << "\t-o <string> Output Filename" << std::endl;
        std::cout << "\t-s <int> Number of Iterations" << std::endl;
        std::cout << "\t-t <double> Threshold for MAC" << std::endl;
        std::cout << "\t-d <double> Timestep" << std::endl;
        std::cout << "\t-V <optional flag> Visualization Window" << std::endl;
        std::cout << "\t-f <optional flag> Use the Flat Tree" << std::endl;
        exit(0);
    }
        
    bool has_i = false, has_o = false, has_s = false;
    bool has_t = false, has_d = false;
    
    opts->flag = false;
    opts->flat = false;
    
    struct option l_opts[] = {
        {"inputfilename",    required_argument, NULL, 'i'},
        {"outputfilename",   required_argument, NULL, 'o'},
        {"steps",            required_argument, NULL, 's'},
        {"theta",            required_argument, NULL, 't'},
        {"dt",               required_argument, NULL, 'd'},
        {"flag",             no_argument,       NULL, 'V'},
        {"flat",             no_argument,       NULL, 'f'},
        { NULL,              0,                 NULL,  0 }
    };

    int ind, c;
    while ((c = getopt_long(argc, argv, ":i:o:s:t:d:Vf", l_opts, &ind)) != -1)
    {
        switch (c)
        {
        case 0:
            break;
        case 'i':
            opts->inputfilename = (char *)optarg;
            has_i = true;
            break;
        case 'o':
            opts->outputfilename = (char *)optarg;
            has_o = true;
            break;
        case 's':
            opts->steps = atoi((char *)optarg);
            has_s = true;
            break;
        case 't':
            opts->theta = strtod((char *)optarg, nullptr);
            has_t = true;
            break;
        case 'd':
            opts->dt = strtod((char *)optarg, nullptr);
            has_d = true;
            break;
        case 'V':
            opts->flag = true;
            break;
        case 'f':
            opts->flat = true;
            break;
        case ':':
            std::cerr << argv[0] << ": option -" << (char)optopt << " requires an argument." << std::endl;
            exit(1);
        }
    }
    if (!(has_i && has_o && has_s && has_t && has_d))
    {
        std::cerr << "Missing required options:";
        if (!has_i) std::cerr << " -i";
        if (!has_o) std::cerr << " -o";
        if (!has_s) std::cerr << " -s";
        if (!has_t) std::cerr << " -t";
        if (!has_d) std::cerr << " -d";
        std::cerr << std::endl;
        exit(1);
    }
}
