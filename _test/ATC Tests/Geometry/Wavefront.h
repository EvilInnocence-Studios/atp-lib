// MyTestSuite.h
#include <cxxtest/TestSuite.h>

#include "atc/geometry.hpp"

class WavefrontTestSuite : public CxxTest::TestSuite 
{
	public:
		void testLoad( void )
		{
			ATC::Geometry::Mesh* object;
			TS_ASSERT_THROWS_NOTHING(object = ATC::Geometry::File::Wavefront::load("K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Geometry\\_files\\sphere.obj").release());

			//Make sure all the entity counts are correct
			TS_ASSERT_EQUALS(object->vertices().size(), 482);	//Proper vertex count
			TS_ASSERT_EQUALS(object->textures().size(), 559);	//Proper texture count
			TS_ASSERT_EQUALS(object->normals().size(), 1984);	//Proper normal count
			TS_ASSERT_EQUALS(object->faces().size(),    512);	//Proper face count

			//Cleanup
			TS_ASSERT_THROWS_NOTHING(delete object);
		}

		void testSave( void )
		{
			ATC::Geometry::Mesh* object;
			ATC::Geometry::Mesh* objectCopy;

			//Copy an object file
			TS_ASSERT_THROWS_NOTHING(object = ATC::Geometry::File::Wavefront::load("K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Geometry\\_files\\sphere.obj").release());
			TS_ASSERT_THROWS_NOTHING(ATC::Geometry::File::Wavefront::save("K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Geometry\\_files\\sphere_copy.obj",object));

			//Reload saved object
			TS_ASSERT_THROWS_NOTHING(objectCopy = ATC::Geometry::File::Wavefront::load("K:\\Programming\\lib\\atc\\_test\\ATC Tests\\Geometry\\_files\\sphere_copy.obj").release());

			//Make sure all the entity counts are correct
			TS_ASSERT_EQUALS(object->vertices().size(), objectCopy->vertices().size());	//Proper vertex count
			TS_ASSERT_EQUALS(object->textures().size(), objectCopy->textures().size());	//Proper texture count
			TS_ASSERT_EQUALS(object->normals().size(),  objectCopy->normals().size() );	//Proper normal count
			TS_ASSERT_EQUALS(object->faces().size(),    objectCopy->faces().size()   );	//Proper face count

			//Cleanup
			TS_ASSERT_THROWS_NOTHING(delete object);
			TS_ASSERT_THROWS_NOTHING(delete objectCopy);
		}
};
