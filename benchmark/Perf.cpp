// Perf.cpp : Performance for the min max algorithm
//
// https://github.com/google/benchmark/blob/main/docs/user_guide.md
// https://github.com/google/benchmark/blob/main/docs/tools.md
// https://ashvardanian.com/posts/google-benchmark/
#include <iostream>
#include <array>
#include <random>
#include "MathFunctionsReference.h"
#include "VLCExperiment.h"
#include "MIPPExperiment.h"
#include "Maths.h"


#include <tbb/parallel_reduce.h>
#include <tbb/parallel_for.h>
#include <benchmark/benchmark.h>

#include <opencv2/core/core.hpp>

class AtanData : public benchmark::Fixture {
protected:
	void SetUp(::benchmark::State& state) override {
		m_elements = state.range(0);
		yVec.resize(m_elements);
		xVec.resize(m_elements);
		retVec.resize(m_elements);
		MathFunctions::MathUtils math_utils;


		math_utils.random_range(yVec, xVec.size(), -3.0f, 45.0f);
		math_utils.random_range(xVec, yVec.size(), -3.0f, 45.0f);



	}
	//void TearDown(::benchmark::State& state) {
	//	//std::cout << "TearDown" << std::endl;
	//	pc_data.clear();
	//}

	size_t m_elements;

	std::vector<float> yVec;
	std::vector<float> xVec;
	std::vector<float> retVec;
};




BENCHMARK_DEFINE_F(AtanData, atan2_32f_vectorVCL)(benchmark::State& state) {
	for (auto _ : state) {
		VLCExperiment::atan2_32f_vector_func(xVec.data(), yVec.data(), retVec.data(), xVec.size());
	}
}

BENCHMARK_DEFINE_F(AtanData, atan2_32f_vectorMIPP)(benchmark::State& state) {
	for (auto _ : state) {
		MIPPExperiment::atan2_32f_MIPP_vector_func(xVec.data(), yVec.data(), retVec.data(), xVec.size());
	}
}

BENCHMARK_DEFINE_F(AtanData, atan2_32f_vectorOpenCV)(benchmark::State& state) {
	for (auto _ : state) {
		for (size_t i = 0; i < retVec.size(); ++i) {
			retVec[i] = cv::fastAtan2(yVec[i], xVec[i]);
			//vecRef[i] = MathFunctionsReference::atan_f32(yVec[i], xVec[i]);

		}
	}
}



BENCHMARK_REGISTER_F(AtanData, atan2_32f_vectorVCL)->Arg(1 << 10)
->Arg(2 << 10)
->Arg(4 << 10)
->Arg(8 << 10)
->Arg(16 << 10)
->Arg(32 << 10)
->Arg(64 << 10)
->Arg(128 << 10)
->Arg(256 << 10)
->Arg(512 << 10)
->Arg(1024 << 10)
->Arg(2048 << 10)->Unit(benchmark::kNanosecond);;


BENCHMARK_REGISTER_F(AtanData, atan2_32f_vectorMIPP)->Arg(1 << 10)
->Arg(2 << 10)
->Arg(4 << 10)
->Arg(8 << 10)
->Arg(16 << 10)
->Arg(32 << 10)
->Arg(64 << 10)
->Arg(128 << 10)
->Arg(256 << 10)
->Arg(512 << 10)
->Arg(1024 << 10)
->Arg(2048 << 10)->Unit(benchmark::kNanosecond);;


BENCHMARK_REGISTER_F(AtanData, atan2_32f_vectorOpenCV)->Arg(1 << 10)
->Arg(2 << 10)
->Arg(4 << 10)
->Arg(8 << 10)
->Arg(16 << 10)
->Arg(32 << 10)
->Arg(64 << 10)
->Arg(128 << 10)
->Arg(256 << 10)
->Arg(512 << 10)
->Arg(1024 << 10)
->Arg(2048 << 10)->Unit(benchmark::kNanosecond);;





BENCHMARK_MAIN();



