# MPI smoke test for the conda-forge viskores MPI variants:
# builds against the installed package, see mpi_test.cxx
cmake_minimum_required(VERSION 3.15 FATAL_ERROR)
project(ViskoresMPITest CXX)

find_package(Viskores REQUIRED)

if(NOT Viskores_ENABLE_MPI)
  message(FATAL_ERROR "Viskores was found, but it was built without MPI support")
endif()

# MPI::MPI_CXX is provided by find_package(Viskores) for MPI builds
add_executable(mpi_test mpi_test.cxx)
target_link_libraries(mpi_test PRIVATE viskores::cont MPI::MPI_CXX)
