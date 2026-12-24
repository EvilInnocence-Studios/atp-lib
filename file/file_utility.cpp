#include "utility.hpp"

#include "direct.h"

#include "atc/string.hpp"

#include "boost/filesystem/operations.hpp"
#include "boost/filesystem/convenience.hpp"
#include "boost/filesystem/path.hpp"
#include <boost/iostreams/device/file.hpp>
#include <boost/iostreams/filter/bzip2.hpp>
#include <boost/iostreams/filter/gzip.hpp>
#include <boost/iostreams/copy.hpp>
#include <boost/asio.hpp>

std::string g_workingDir = ATC::File::currentDirectory();

namespace ATC
{
	namespace File
	{
		std::string currentDirectory()
		{
			char dirName[_MAX_PATH];
			_getcwd(dirName,_MAX_PATH);
			std::string dir(dirName);

			return dir;
		}

		void setWorkingDirectory(std::string dir)
		{
			g_workingDir = dir;
		}

		std::string fullPath(std::string fileNameRelative)
		{
			return g_workingDir + pathDelimiter(fileNameRelative) + fileNameRelative;
		}

		//Assumption is that file is under the current working directory
		std::string relativePath(std::string fileNameFull)
		{
			return ATC::String::str_replace(fileNameFull,currentDirectory() + pathDelimiter(fileNameFull),"");
		}

		std::string fileName(std::string fileNameFull)
		{
			if(fileNameFull.length() == 0) return "";

			std::vector<std::string> pathParts = ATC::String::explode(pathDelimiter(fileNameFull),fileNameFull);
			return pathParts[pathParts.size()-1];
		}

		std::string dirName(std::string fileNameFull)
		{
			std::vector<std::string> pathParts = ATC::String::explode(pathDelimiter(fileNameFull),fileNameFull);
			pathParts.erase(pathParts.begin() + pathParts.size() - 1);
			return ATC::String::implode(pathDelimiter(fileNameFull),pathParts);
		}

		std::string extension(std::string fileName)
		{
			std::vector<std::string> parts = ATC::String::explode(".",fileName);
			return parts.size() == 0 ? "" : parts[parts.size()-1];
		}

		void createDirectory(std::string fileNameFull)
		{
			std::string dir = dirName(fileNameFull);

			if(!boost::filesystem::exists(dir.c_str()))
			{
				boost::filesystem::create_directories(dir.c_str());
			}
		}

		std::string getContents(std::string fileNameFull)
		{
			std::ifstream inFile(fileNameFull.c_str());
			std::string contents;
			char line[2048];

			while(inFile)
			{
				inFile.getline(line,2048);
				std::string temp(line);
				contents += temp + "\n";
			}
			inFile.close();

			return contents;
		}

		void writeContents(std::string fileNameFull, std::string contents)
		{
			createDirectory(fileNameFull);
			std::ofstream outFile(fileNameFull.c_str());
			outFile << contents;
			outFile.close();
		}

		std::string pathDelimiter(std::string path)
		{
			if(path.find("\\") != std::string::npos) return "\\";
			if(path.find("/") != std::string::npos) return "/";
			if(path.find(":") != std::string::npos) return ":";
			return "\\";
		}

		void download(std::string host, std::string url, std::string fileName)
		{
			//Connect to resource
			boost::asio::ip::tcp::iostream inStream(host.c_str(), "http");
			inStream.flags(std::ios::binary);
			
			//Send request
			inStream << "GET " << url << " HTTP/1.1\r\n"
				<< "Host: " << host << "\r\n"
				<< "Connection: close\r\n"
				<< "\r\n"
				<< std::flush;

			//Don't truncate the output file if the input file is not available
			if(!inStream) return;

			//Initialize output file
			std::ofstream outFile(fileName.c_str(), std::ios::binary);

			//Don't need file headers
			bool inContent = false;
			while(inStream && !inContent)
			{
				std::string line;
				std::getline(inStream,line);
				if(line.length() <= 1) inContent = true;
			}

			//Download file
			std::istream_iterator<unsigned char> begin(inStream);
			std::istream_iterator<unsigned char> end;
			std::ostream_iterator<unsigned char> begin2(outFile);
			std::copy(begin, end, begin2);

			//Close streams
			inStream.close();
			outFile.close();
		}

		void copy(std::string src, std::string dest)
		{
			if(!boost::filesystem::exists(src.c_str())) return;

			std::fstream inFile;
			inFile.open(src.c_str(),std::fstream::in | std::fstream::binary);
			inFile<<std::noskipws;

			std::fstream outFile;
			outFile.open(dest.c_str(),std::fstream::out | std::fstream::binary | std::fstream::trunc);

			std::istream_iterator<unsigned char> begin(inFile);
			std::istream_iterator<unsigned char> end;
			std::ostream_iterator<unsigned char> begin2(outFile);
			std::copy(begin, end, begin2);
		}

		std::set<std::string> fileList(std::string path, int flags)
		{
			boost::filesystem::path full_path(boost::filesystem::initial_path<boost::filesystem::path>());
			full_path = boost::filesystem::system_complete(boost::filesystem::path(path.c_str()));
			std::set<std::string> files;

			if(boost::filesystem::exists(full_path) && boost::filesystem::is_directory(full_path))
			{

				boost::filesystem::directory_iterator end_iter;
				for(boost::filesystem::directory_iterator dir_itr( full_path ); dir_itr != end_iter; ++dir_itr)
				{
					std::string fullPath = path + pathDelimiter(path) + dir_itr->path().filename();
					if(flags & LowerCase) fullPath = ATC::String::toLower(fullPath);

					if(
						boost::filesystem::is_directory( dir_itr->status())
						&& dir_itr->path().filename() != "."
						&& dir_itr->path().filename() != ".."
					)
					{
						if(flags & ShowDirectories)
						{
							files.insert(
								(flags & FullPaths)
								? fullPath
								: dir_itr->path().filename()
							);
						}

						if(flags & Recursive)
						{
							std::set<std::string> newFiles = fileList(fullPath,flags);
							files.insert(newFiles.begin(),newFiles.end());
						}
					}
					else if(boost::filesystem::is_regular_file( dir_itr->status()) && (flags & ShowFiles))
					{
						files.insert(
							(flags & FullPaths)
							? fullPath
							: dir_itr->path().filename()
						);
					}
				}
			}

			return files;
		}

		namespace Gzip
		{
			void decompress(std::string fileName, std::string newFile)
			{
				boost::iostreams::filtering_istream in;
				in.push(boost::iostreams::gzip_decompressor());
				std::ifstream inFile(fileName.c_str(), std::ios_base::in | std::ios_base::binary);
				in.push(inFile);
				
				std::ofstream outFile(newFile.c_str(), std::ios_base::out | std::ios_base::binary);
				boost::iostreams::copy(in,outFile);
				outFile.close();
			}

			void compress(std::string fileName, std::string contents)
			{
				std::stringstream strStream;
				strStream<<contents;
				
				boost::iostreams::filtering_istream out;
				out.push(boost::iostreams::gzip_compressor());
				out.push(strStream);

				std::ofstream outFile(fileName.c_str(), std::ios_base::out | std::ios_base::binary);
				boost::iostreams::copy(out,outFile);
				outFile.close();
			}
		}

		namespace Zip
		{
			void decompress(std::string fileName, std::string newFile)
			{
				boost::iostreams::filtering_istream in;
				in.push(boost::iostreams::bzip2_decompressor());
				std::ifstream inFile(fileName.c_str(), std::ios_base::in | std::ios_base::binary);
				in.push(inFile);
				
				std::ofstream outFile(newFile.c_str(), std::ios_base::out | std::ios_base::binary);
				boost::iostreams::copy(in,outFile);
				outFile.close();
			}

			void compress(std::string fileName, std::string contents)
			{
				std::stringstream strStream;
				strStream<<contents;
				
				boost::iostreams::filtering_istream out;
				out.push(boost::iostreams::bzip2_compressor());
				out.push(strStream);

				std::ofstream outFile(fileName.c_str(), std::ios_base::out | std::ios_base::binary);
				boost::iostreams::copy(out,outFile);
				outFile.close();
			}
		}
	}
}
