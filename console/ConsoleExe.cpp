// MinMax.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <random>
#include "VLCExperiment.h"
#include "MIPPExperiment.h"
#include "Maths.h"
#include "MathFunctionsReference.h"
#include "StopWatch.h"
#include "assert.h"


#define MIPP_LIB


void test_performance_atan2(const int size) {
    float* x_ptr = (float*)malloc(sizeof(float) * size);
    float* y_ptr = (float*)malloc(sizeof(float) * size);
    float* ret_MIPP_ptr = (float*)malloc(sizeof(float) * size);
    float* ret_vl_ptr = (float*)malloc(sizeof(float) * size);
    float* ret_vl2_ptr = (float*)malloc(sizeof(float) * size);
    float* ret_ptr = (float*)malloc(sizeof(float) * size);
    float* ret_ref_ptr = (float*)malloc(sizeof(float) * size);
    MathFunctions::MathUtils math_utils;
    math_utils.random_data(x_ptr, 3.0f, size, 23);
    math_utils.random_data(y_ptr, 3.0f, size, 45);
    TimeFunctions::StopWatch stop_watch;
    int many = 100;
    for (int i = 0; i < size; i++) {
       /* y_ptr[i] = 2;
        x_ptr[i] = 3;*/
        ret_ref_ptr[i] = MathFunctionsReference::atan_f32(y_ptr[i], x_ptr[i]);

    }
#ifdef MIPP_LIB
    stop_watch.Start();
    for (int i = 0; i < many; i++) {
        MIPPExperiment::atan2_32f_MIPP_vector_func(x_ptr, y_ptr, ret_MIPP_ptr, size);

    }
    stop_watch.Stop();
#endif
    double atan2_32f_MIPP_vector_func_ms = stop_watch.GetElapsedTime(TimeFunctions::StopWatch::MILLISECONDS);


    stop_watch.Start();
    for (int i = 0; i < many; i++) {
        VLCExperiment::atan2_32f_vector_func(x_ptr, y_ptr, ret_vl_ptr, size);

    }
    stop_watch.Stop();
    double atan2_32f_vector_func_ms = stop_watch.GetElapsedTime(TimeFunctions::StopWatch::MILLISECONDS);

    /*stop_watch.Start();
    for (int i = 0; i < many; i++) {
        atan2_32f_vector_builtin_func(x_ptr, y_ptr, ret_vl2_ptr, size);

    }
    stop_watch.Stop();
    double atan2_32f_vector_builtin_func_ms = stop_watch.GetElapsedTime(TimeFunctions::StopWatch::MILLISECONDS);


    stop_watch.Start();
    for (int i = 0; i < many; i++) {
        atan2_32f_vector_mine_func(x_ptr, y_ptr, ret_ptr, size);
    }
    stop_watch.Stop();*/
    float mse_MIPP_error = math_utils.normM(ret_MIPP_ptr, ret_ref_ptr, size);
    /*float mse_mine_error = math_utils.normM(ret_ptr, ret_ref_ptr, size);*/
    float mse_vl_error = math_utils.normM(ret_vl_ptr, ret_ref_ptr, size);
    /*float mse_vl_builtin_error = math_utils.normM(ret_vl2_ptr, ret_ref_ptr, size);
    double atan2_32f_vector_mine_func_ms = stop_watch.GetElapsedTime(TimeFunctions::StopWatch::MILLISECONDS);*/
    //Display::DisplayFunctions::print_matrix(ret_vl_ptr, size);
    //Display::DisplayFunctions::print_matrix(ret_ptr, size);
    //Display::DisplayFunctions::print_matrix(ret_ptr, size);
    //Display::DisplayFunctions::print_matrix(ret_vl2_ptr, size);
    //Display::DisplayFunctions::print_matrix(ret_ref_ptr, size);
    std::cout << "Size " << size << std::endl;
    std::cout << "mse_vl_error=" << mse_vl_error << std::endl;
    //std::cout << "mse_mine_error=" << mse_mine_error << std::endl;
    //std::cout << "mse_vl_builtin_error=" << mse_vl_builtin_error << std::endl;
    std::cout << "mse_MIPP_error=" << mse_MIPP_error << std::endl;
    std::cout << "atan2_32f_MIPP_vector_func  in " << atan2_32f_MIPP_vector_func_ms / (double)many << " milliseconds executions " << many << std::endl;
    std::cout << "atan2_32f_vector_func  in " << atan2_32f_vector_func_ms / (double)many << " milliseconds executions " << many << std::endl;
    //std::cout << "atan2_32f_vector_builtin_func_ms  in " << atan2_32f_vector_builtin_func_ms / (double)many << " milliseconds executions " << many << std::endl;
    //std::cout << "atan2_32f_vector_mine_func  in " << atan2_32f_vector_mine_func_ms / (double)many << " milliseconds executions " << many << std::endl;


    free(x_ptr);
    free(y_ptr);
    free(ret_vl_ptr);
    free(ret_ptr);
    free(ret_ref_ptr);
    free(ret_MIPP_ptr);

}

int main()
{
    constexpr float x = 2;
    constexpr float y = 3;
    constexpr float expected = 33.6901;

    float ret = MathFunctionsReference::atan_f32(y, x);
    std::cout << "Val=" << ret << std::endl;
    test_performance_atan2(80000000);
	return EXIT_SUCCESS;
}
