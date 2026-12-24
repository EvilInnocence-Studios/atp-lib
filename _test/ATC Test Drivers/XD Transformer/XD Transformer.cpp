#include <string>
#include <vector>
#include <iostream>

#include "atc/geometry.hpp"
#include "atc/algorithms.hpp"
#include "atc/math.hpp"
#include "atc/abstract/serializable.hpp"

int main(int argc, char* argv[])
{
	//Set geometry file locations
	std::string dir = "K:\\Programming\\lib\\atc\\_test\\ATC Test Drivers\\XD Transformer\\_files\\";
	std::string srcFile = "Vicky 4.obj";
	std::string targetFile = "Cookie.obj";

	//std::string subjectFileOrig = "V4 Nova Shirt - Source.obj";
	//std::string subjectFileConverted = "Cookie Nova Shirt - Converted.obj";

	std::string subjectFileOrig = "V4 Heartsong - Source.obj";
	std::string subjectFileConverted = "Cookie Heartsong - Converted.obj";

	//Load source object and test serialization
	std::cout<<"Loading source object..."<<std::endl;
	std::auto_ptr<ATC::Geometry::Mesh> source = ATC::Geometry::File::Wavefront::load(dir + srcFile);
	std::cout<<"Serializing source object..."<<std::endl;
	source->serializeVertices(dir + srcFile + ".dat");
	std::cout<<"Unserializing source object..."<<std::endl;
	ATC::Math::PointList sourcePoints;
	sourcePoints.unSerializeFromFile(dir + srcFile + ".dat");

	//Load target object and test serialization
	std::cout<<"Loading target object..."<<std::endl;
	std::auto_ptr<ATC::Geometry::Mesh> target = ATC::Geometry::File::Wavefront::load(dir + targetFile);
	std::cout<<"Serializing target object..."<<std::endl;
	target->serializeVertices(dir + targetFile + ".dat");
	std::cout<<"Unserializing target object..."<<std::endl;
	ATC::Math::PointList targetPoints;
	targetPoints.unSerializeFromFile(dir + targetFile + ".dat");
	

	//Load clothing object
	std::cout<<"Loading clothing object..."<<std::endl;
	std::auto_ptr<ATC::Geometry::Mesh> subjectOrig = ATC::Geometry::File::Wavefront::load(dir + subjectFileOrig);

	std::map<std::string, bool> rigidGroups;

	//Nova rigid groups
	//rigidGroups["body"] = false;
	//rigidGroups["zippertrack"] = false;
	//rigidGroups["seam"] = false;
	//rigidGroups["zipper"] = true;

	//Heartsong rigid groups
	rigidGroups["deco"] = true;
	rigidGroups["decoBelly"] = true;
	rigidGroups["trim"] = false;
	rigidGroups["body"] = false;
	rigidGroups["strap"] = false;

	//Setup transformer and test serialization
	std::cout<<"Setting up transformer..."<<std::endl;
	ATC::Algorithms::Transformer transformer(source.get(),target.get());
	//ATC::Algorithms::Transformer transformer;
	transformer.numPoints(10);
	transformer.falloff(2.0);
	transformer.convertRigidly(true);
	transformer.useRigidInTransform(false);
	std::cout<<"Serializing transformer..."<<std::endl;
	transformer.serializeToFile(dir + "transformer.dat");
	std::cout<<"Unserializing transformer..."<<std::endl;
	//transformer.unSerializeFromFile(dir + "transformer.dat");

	//Transform clothing
	std::cout<<"Transforming clothing..."<<std::endl;
	std::auto_ptr<ATC::Geometry::Mesh> subjectConverted = transformer.convert(subjectOrig.get(),rigidGroups);

	//Save converted clothing
	std::cout<<"Saving converted clothing..."<<std::endl;
	ATC::Geometry::File::Wavefront::save(dir + subjectFileConverted,subjectConverted.get());

	return 0;
}
