#ifndef atc_opencl_h
#define atc_opencl_h

#include "CL/cl.hpp"

#include <vector>
#include <string>
#include <map>

namespace ATC
{
	namespace Algorithms
	{
		class OpenCL
		{
			public:
				OpenCL(std::string code = "");
				~OpenCL();

				bool addBuffer(unsigned int index, unsigned int length, void* buffer);

				bool loadCode(std::string fileName);
				bool setCode(std::string code);

				void dimensions(unsigned int d);
				unsigned int dimensions();

				void dimensionSize(unsigned int d, unsigned int size);
				unsigned int dimensionSize(unsigned int d);

				bool run(std::string entryPoint);
				bool run();

				void defaultEntryPoint(std::string entry);
				std::string defaultEntryPoint();

				bool fetchResults(unsigned int bufferIndex, unsigned int size, void* outBuffer);

				void error(std::string message);
				void clearError();
				bool isError();
				std::string errorMsg();

			private:
				bool _buildProgram();

				std::vector<cl::Platform> m_platforms;
				cl::Context m_context;
				std::map<unsigned int, cl::Buffer*> m_buffers;
				std::vector<cl::Device> m_devices;
				std::string m_code;
				cl::Program m_program;
				cl::Kernel m_kernel;

				unsigned int m_dimensions;
				unsigned int* m_dimensionSizes;

				std::string m_entryPointDefault;

				bool m_isError;
				std::string m_errorState;
		};
	}
}

#endif
