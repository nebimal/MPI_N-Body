#include <mpi.h>
#include <iostream>
#include <memory>
#include <vector>
#include "argparse.hpp"
#include "barnes.hpp"
#include "io.hpp"

int main(int argc, char **argv)
{
    MPI_Init(&argc, &argv);

    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Read command line options and input particles
    struct options_t opts;
    get_opts(argc, argv, &opts);

    std::vector<particleValues> particles;
    read_file(opts.inputfilename, &particles);

    size_t n = particles.size();
    std::vector<double> fx(n), fy(n);

    double start = MPI_Wtime();

    for (int step = 0; step < opts.steps; step++) {
        // Step 1: Build the tree from the current positions
        std::unique_ptr<Node> root = buildTree(particles);

        // Step 2: Compute every force BEFORE moving any particle
        for (size_t i = 0; i < n; i++) {
            fx[i] = 0.0;
            fy[i] = 0.0;
            if (particles[i].mass == -1) continue;   // lost particle
            calculateForce(particles[i], root.get(), particles,
                           opts.theta, fx[i], fy[i]);
        }

        // Step 3: Move every particle
        for (size_t i = 0; i < n; i++) {
            updateParticle(particles[i], fx[i], fy[i], opts.dt);
        }
    }

    double end = MPI_Wtime();

    // Only rank 0 prints the time and writes the output
    if (rank == 0) {
        std::cout << end - start << std::endl;
        write_file(opts.outputfilename, particles);
    }

    MPI_Finalize();
    return 0;
}