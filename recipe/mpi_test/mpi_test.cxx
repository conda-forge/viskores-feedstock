// MPI smoke test for the conda-forge viskores MPI variants.
//
// Usage: mpiexec -n <N> mpi_test <N>
//
// Every rank creates a small uniform data set with a point field that is
// constant and equal to its rank. FieldRangeGlobalCompute reduces the field
// range over the communicator registered with Viskores' EnvironmentTracker,
// so on every rank the result must be [0, N - 1].

#include <viskores/Range.h>
#include <viskores/cont/DataSet.h>
#include <viskores/cont/DataSetBuilderUniform.h>
#include <viskores/cont/EnvironmentTracker.h>
#include <viskores/cont/FieldRangeGlobalCompute.h>
#include <viskores/cont/Initialize.h>

#include <viskores/thirdparty/diy/diy.h>
#include <viskores/thirdparty/diy/environment.h>

#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#ifndef VISKORES_ENABLE_MPI
#error "Viskores was built without MPI support (VISKORES_ENABLE_MPI is not defined)"
#endif

int main(int argc, char* argv[])
{
  viskoresdiy::mpi::environment env(argc, argv);
  viskoresdiy::mpi::communicator world;
  viskores::cont::EnvironmentTracker::SetCommunicator(world);

  viskores::cont::Initialize(argc, argv, viskores::cont::InitializeOptions::DefaultAnyDevice);

  const int rank = world.rank();
  const int size = world.size();

  if (argc != 2)
  {
    if (rank == 0)
    {
      std::cerr << "Usage: mpiexec -n <N> " << argv[0] << " <N>" << std::endl;
    }
    return EXIT_FAILURE;
  }

  // guards against a launcher that starts N independent singleton processes
  const int expected_size = std::stoi(argv[1]);
  if (size != expected_size)
  {
    std::cerr << "rank " << rank << ": communicator size is " << size << ", expected "
              << expected_size << std::endl;
    return EXIT_FAILURE;
  }

  viskores::cont::DataSet dataset =
    viskores::cont::DataSetBuilderUniform::Create(viskores::Id3(3, 3, 3));
  const std::vector<viskores::Float64> values(
    static_cast<std::size_t>(dataset.GetNumberOfPoints()), static_cast<viskores::Float64>(rank));
  dataset.AddPointField("rank", values);

  const viskores::Range range =
    viskores::cont::FieldRangeGlobalCompute(dataset, "rank").ReadPortal().Get(0);

  std::cout << "rank " << rank << "/" << size << ": global range of field 'rank' is ["
            << range.Min << ", " << range.Max << "]" << std::endl;

  if (range.Min != 0.0 || range.Max != static_cast<viskores::Float64>(size - 1))
  {
    std::cerr << "rank " << rank << ": expected global range [0, " << size - 1 << "]"
              << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
