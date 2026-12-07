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

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Read command line options and input particles
    struct options_t opts;
    get_opts(argc, argv, &opts);

    std::vector<particleValues> particles;
    read_file(opts.inputfilename, &particles);

    size_t n = particles.size();

    // This rank's particles: [start, end)
    size_t start = rank * n / size;
    size_t end   = (rank + 1) * n / size;

    // Every rank's piece size and offset, in bytes
    std::vector<int> counts(size), displs(size);
    for (int r = 0; r < size; r++) {
        size_t r_start = r * n / size;
        size_t r_end   = (r + 1) * n / size;
        counts[r] = (r_end - r_start) * sizeof(particleValues);
        displs[r] = r_start * sizeof(particleValues);
    }

    std::vector<double> fx(n), fy(n);

    // Flat tree: created once and reused every step (only used with -f)
    FlatTree flatTree;

    double startTime = MPI_Wtime();

    for (int step = 0; step < opts.steps; step++) {
        // Every rank builds the full tree (flat tree with -f, original without)
        std::unique_ptr<Node> root;
        if (opts.flat)
            buildFlatTree(flatTree, particles);
        else
            root = buildTree(particles);

        // Forces for this rank's particles only
        for (size_t i = start; i < end; i++) {
            fx[i] = 0.0;
            fy[i] = 0.0;
            if (particles[i].mass == -1) continue;
            if (opts.flat)
                calculateForceFlat(particles[i], flatTree, 0, particles,
                                   opts.theta, fx[i], fy[i]);
            else
                calculateForce(particles[i], root.get(), particles,
                               opts.theta, fx[i], fy[i]);
        }

        // Update this rank's particles only
        for (size_t i = start; i < end; i++) {
            updateParticle(particles[i], fx[i], fy[i], opts.dt);
        }

        // Share updated slices so every rank has all new positions
        MPI_Allgatherv(MPI_IN_PLACE, 0, MPI_DATATYPE_NULL,
                    particles.data(), counts.data(), displs.data(), MPI_BYTE,
                    MPI_COMM_WORLD);
    }

    double endTime = MPI_Wtime();

    // Only rank 0 prints the time and writes the output
    if (rank == 0) {
        std::cout << endTime - startTime << std::endl;
        write_file(opts.outputfilename, particles);
    }

    MPI_Finalize();
    return 0;
}