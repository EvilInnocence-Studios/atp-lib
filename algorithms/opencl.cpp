#include "opencl.hpp"

#include "atc/atc.hpp"
#include "atc/string.hpp"

#include <istream>
#include <fstream>

namespace ATC
{
	namespace Algorithms
	{
		OpenCL::OpenCL(std::string code)
		{
			cl_int err;

			clearError();

			//Get the platform list
			cl::Platform::get(&m_platforms);
			if(m_platforms.size() ==0) {error("Could not get platform list"); return;}
			
			//Create device context
			cl_context_properties cProps[3] = {CL_CONTEXT_PLATFORM, (cl_context_properties)(m_platforms[0])(), 0};
			m_context = cl::Context(CL_DEVICE_TYPE_CPU, cProps, NULL, NULL, &err);
			if(err) {error("Could not create context"); return;}

			//Get the device list
			m_devices = m_context.getInfo<CL_CONTEXT_DEVICES>();
			if(m_devices.size() == 0) {error("Could not get device list"); return;}

			if(code.length() > 0)
			{
				setCode(code);
			}

			//Set default dimensions to 1
			m_dimensionSizes = NULL;
			dimensions(1);
		}

		OpenCL::~OpenCL()
		{
			FOREACH(m_buffers, iter)
			{
				cl::Buffer* buffer = iter->second;
				delete buffer;
			}
		}

		bool OpenCL::addBuffer(unsigned int index, unsigned int length, void* buffer)
		{
			cl_int err;

			cl::Buffer* clBuffer = new cl::Buffer(m_context, CL_MEM_READ_WRITE | CL_MEM_USE_HOST_PTR, length, buffer, &err);
			if(err) {error("Could not add buffer"); return false;}

			if(m_buffers.find(index) != m_buffers.end())
			{
				delete m_buffers[index];
			}
			m_buffers[index] = clBuffer;

			return true;
		}

		bool OpenCL::loadCode(std::string fileName)
		{
			//Load the kernel processing code
			std::ifstream inFile(fileName.c_str());
			if(!inFile.is_open()) return false;
			std::string prog(std::istreambuf_iterator<char>(inFile), (std::istreambuf_iterator<char>()));
			return setCode(prog);
		}

		bool OpenCL::setCode(std::string code)
		{
			m_code = code;
			return _buildProgram();
		}

		void OpenCL::dimensions(unsigned int d)
		{
			if(d > 3) return;

			m_dimensions = d;

			if(m_dimensionSizes != NULL) delete[] m_dimensionSizes;
			m_dimensionSizes = new unsigned int[d];
		}

		unsigned int OpenCL::dimensions()
		{
			return m_dimensions;
		}

		void OpenCL::dimensionSize(unsigned int d, unsigned int size)
		{
			if(d >= m_dimensions) return;

			m_dimensionSizes[d] = size;
		}

		unsigned int OpenCL::dimensionSize(unsigned int d)
		{
			if(d >= m_dimensions) return 0;

		}

		bool OpenCL::_buildProgram()
		{
			//Create and build the program
			cl::Program::Sources source(1, std::make_pair(m_code.c_str(), m_code.length() + 1));
			m_program = cl::Program(m_context, source);
			cl_int err = m_program.build(m_devices, "");
			if(err)
			{
				std::string log = m_program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(m_devices[0],&err);
				error(log);
				return false;
			}

			return true;
		}

		bool OpenCL::run()
		{
			return run(m_entryPointDefault);
		}

		bool OpenCL::run(std::string entryPoint)
		{
			cl_int err;

			//Define the kernel (entry point for the processing code)
			cl::Kernel kernel(m_program, entryPoint.c_str(), &err);
			if(err) {error("Could not create kernel"); return false;}

			//Set the kernel arguments
			FOREACH(m_buffers, iter)
			{
				unsigned int index = iter->first;
				cl::Buffer* buffer = iter->second;

				err = kernel.setArg(index, *buffer);
				if(err) {error("Could not set kernel argument " + ATC::String::toString<>(index)); return false;}
			}

			//Create the command queue
			cl::CommandQueue queue(m_context, m_devices[0], 0, &err);
			if(err) {error("Could not create command queue"); return false;}

			//Create the range
			std::auto_ptr<cl::NDRange> range;
			switch(m_dimensions)
			{
				case 1: range.reset(new cl::NDRange(m_dimensionSizes[0]));												break;
				case 2: range.reset(new cl::NDRange(m_dimensionSizes[0], m_dimensionSizes[1]));							break;
				case 3: range.reset(new cl::NDRange(m_dimensionSizes[0], m_dimensionSizes[1], m_dimensionSizes[2]));	break;
			}

			//Send the work (kernel) to the command queue
			cl::Event doneEvent;
			err = queue.enqueueNDRangeKernel(kernel, cl::NullRange, *range, cl::NullRange, NULL, &doneEvent);
			if(err) {error("Could not process work items"); return false;}

			//Wait until processing is done
			doneEvent.wait();

			return true;
		}

		void OpenCL::defaultEntryPoint(std::string entry)
		{
			m_entryPointDefault = entry;
		}

		std::string OpenCL::defaultEntryPoint()
		{
			return m_entryPointDefault;
		}

		bool OpenCL::fetchResults(unsigned int bufferIndex, unsigned int size, void* outBuffer)
		{
			cl_int err;

			//Create the command queue
			cl::CommandQueue queue(m_context, m_devices[0], 0, &err);
			if(err) {error("Could not create command queue"); return false;}

			//Read the output buffer
			err = queue.enqueueReadBuffer(*(m_buffers[bufferIndex]), CL_TRUE, 0, size, outBuffer);
			if(err) {error("Could not read results"); return false;}

			return true;
		}

		void OpenCL::error(std::string message)
		{
			m_isError = true;
			m_errorState = message;
		}

		void OpenCL::clearError()
		{
			m_isError = false;
			m_errorState = "";
		}

		bool OpenCL::isError()
		{
			return m_isError;
		}

		std::string OpenCL::errorMsg()
		{
			return m_errorState;
		}
	}
}
