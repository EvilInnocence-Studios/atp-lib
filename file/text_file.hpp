#ifndef text_file_h
#define text_file_h

#include <vector>
#include <string>

namespace ATC
{
	namespace File
	{
		class TextFile
		{
			public:
				TextFile();
				TextFile(std::string fileName);
				
				static std::auto_ptr<TextFile> create();
				static std::auto_ptr<TextFile> create(std::string fileName);
				
				TextFile* load(std::string fileName);
				TextFile* save(std::string fileName);
				
				std::string& operator[](int i){return lines[i];}

				TextFile* addLine(std::string text);
				
				TextFile* reset();
				TextFile* nextLine();
				TextFile* prevLine();
				std::string& current();
				bool isValid();

				std::vector<std::string>& getLines();
				
				TextFile* dos();
				TextFile* unix();
				TextFile* mac();
				
				std::string toString();
				
			private:
				std::vector<std::string> lines;
				int curLine;
				std::string lineBreak;
		};
	}
}

#endif