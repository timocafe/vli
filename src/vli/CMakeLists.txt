
########################################################################
#
# Configure Header File Template
#
########################################################################
configure_file (
        "${PROJECT_SOURCE_DIR}/src/vli/config.hpp.in"
        "${PROJECT_BINARY_DIR}/vli/config.hpp"
        )


########################################################################
#
# Configure Header File Template
#
########################################################################

add_library(vli INTERFACE)
target_include_directories(vli INTERFACE
                           $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>
                           $<INSTALL_INTERFACE:include>)
if(TARGET OpenMP::OpenMP_CXX)
    target_link_libraries(vli INTERFACE OpenMP::OpenMP_CXX)
endif()

########################################################################
#
# GPU Kernel Compile
#
########################################################################

if(VLI_COMPILE_GPU)
    CUDA_ADD_LIBRARY(accelerator_gpu  detail/gpu/polynomial_operations.cu)
endif(VLI_COMPILE_GPU)
