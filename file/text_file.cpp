#include <iostream>
#include <fstream>

#include "text_file.hpp"
#include "atc/string/utility.hpp"
#include "atc/concurrency/status.hpp"

#include "boost/filesystem.hpp"

namespace ATC
{
	namespace File
	{
		TextFile::TextFile()
		{
			curLine = 0;
			lineBreak = "\n";
		}

		TextFile::TextFile(std::string fileName)
		{
			load(fileName);
		}

		std::auto_ptr<TextFile> TextFile::create()
		{
			return std::auto_ptr<TextFile>(new TextFile());
		}
		
		std::auto_ptr<TextFile> TextFile::create(std::string fileName)
		{
			TextFile* f = new TextFile();
			f->load(fileName);
			return std::auto_ptr<TextFile>(f);
		}
		
		TextFile* TextFile::load(std::string fileName)
		{
			unsigned int fileSize = (unsigned int)(boost::filesystem::file_size(fileName));
			
			PUSH_STATUS();
			SET_STATUS("Loading text file...");
			SET_PERCENT_DONE(0.0);
			
			std::ifstream inFile(fileName.c_str());
			unsigned int begin = (unsigned int)(inFile.tellg());
			
			lines.clear();
			
			unsigned int i = 0;
			while(inFile)
			{
				i++;
				if(i%10000 == 0)
				{
					SET_PERCENT_DONE((float)((int)inFile.tellg() - begin)/(float)fileSize);
					i=0;
				}
				char temp[32768];
				inFile.getline(temp,32768);
				std::string line = temp;
				lines.push_back(line);
			}
			
			inFile.close();
			
			reset();
			unix();
			
			SET_STATUS("Done loading text file");
			SET_PERCENT_DONE(1.0);
			POP_STATUS();
			
			return this;
		}
		
		TextFile* TextFile::save(std::string fileName)
		{
			std::ofstream outFile;
			int i;
			
			PUSH_STATUS();
			SET_STATUS("Saving text file...");
			SET_PERCENT_DONE(0.0);
			
			outFile.open(fileName.c_str());
			
			for(i=0;i<(int)lines.size();i++)
			{
				SET_PERCENT_DONE((float)i/(float)lines.size());
				outFile<<lines[i]<<lineBreak;
			}
			
			outFile.close();
			
			SET_STATUS("Done saving text file");
			SET_PERCENT_DONE(1.0);
			POP_STATUS();
			
			return this;
		}

		TextFile* TextFile::addLine(std::string text)
		{
			lines.push_back(text);
			return this;
		}
		
		TextFile* TextFile::reset()
		{
			curLine = 0;
			return this;
		}
		
		TextFile* TextFile::nextLine()
		{
			if(isValid())
			{
				curLine++;
				if(curLine>=(int)lines.size())
				{
					curLine = -1;
				}
			}
			return this;
		}
		
		TextFile* TextFile::prevLine()
		{
			if(isValid()) curLine--;
			return this;
		}
		
		std::string& TextFile::current()
		{
			return lines[curLine];
		}
		
		bool TextFile::isValid()
		{
			return curLine>=0;
		}

		std::vector<std::string>& TextFile::getLines()
		{
			return lines;
		}
		
		TextFile* TextFile::dos()
		{
			lineBreak = "\r\n";
			return this;
		}
		
		TextFile* TextFile::unix()
		{
			lineBreak = "\n";
			return this;
		}
	
		TextFile* TextFile::mac()
		{
			lineBreak = "\r";
			return this;
		}
		
		std::string TextFile::toString()
		{
			return String::implode(lineBreak,lines);
		}
	}
}
