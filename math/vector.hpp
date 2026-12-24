#ifndef MATH_VECTOR
#define MATH_VECTOR

#include <vector>

#include <math.h>
#include <iostream>
#include <fstream>
#include <string>

#include <boost/serialization/string.hpp>
#include <boost/archive/binary_oarchive.hpp>
#include <boost/archive/binary_iarchive.hpp>

namespace ATC
{
	namespace Math
	{
		class Vector;

		typedef std::vector<Vector> PointList;
        
		class Vector
		{
			public:
				Vector();
				Vector(float x1, float y1, float z1);
				Vector(std::string strVal);
				
				static Vector Null;
				static Vector X_AXIS;
				static Vector Y_AXIS;
				static Vector Z_AXIS;

		        void Set(float x1, float y1, float z1){x=x1;y=y1;z=z1;}
		
				Vector& operator =(const Vector &v);
				Vector& operator +=(const Vector &v);
				Vector& operator -=(const Vector &v);
		
				//Scalar multiplication/division
				Vector& operator *=(float d);
				Vector& operator /=(float d);
		        friend Vector operator * (const Vector &v, float d);
				friend Vector operator * (float d, const Vector &v);
				friend Vector operator / (const Vector &v, float d);
		
		        //Length-related
				float length() const{return sqrt(x*x + y*y + z*z);};
		        float length2() const{return x*x + y*y + z*z;};
		        Vector normalize() const;

				//Rotation
		        Vector rotate(const Vector &axis, float angle) const;
				Vector rotateTo(const Vector goal, float amount) const;

				//Spherical coordinates
				float psi();
				float theta();

				//String conversion, format = "<x,y,z>"
				std::string toString(std::string brackets = "<>", std::string sep = ", ") const;
				static Vector fromString(std::string s, std::string sep = ",");

				//Vector addition/subtraction
		        friend Vector operator - (const Vector &v1, const Vector &v2);
				friend Vector operator + (const Vector &v1, const Vector &v2);
		
				//Vector dot(*)/cross(^) product
		        friend float operator *(const Vector &v1,const Vector &v2);
				friend Vector operator ^(const Vector &v1,const Vector &v2);
		
				//Comparison
		        friend bool operator ==(const Vector &v1, const Vector &v2);
				friend bool operator !=(const Vector &v1, const Vector &v2);
		
				friend std::ostream& operator<<(std::ostream &out, const Vector &v);
		
				template<class Archive>
				void serialize(Archive & ar, const unsigned int version)
				{
					ar & boost::serialization::make_nvp("x",x);
					ar & boost::serialization::make_nvp("y",y);
					ar & boost::serialization::make_nvp("z",z);
				}

				float x;
				float y;
				float z;
		};
		
		namespace VectorHelpers
        {
	        struct compareLength
	        {
		        bool operator()(Vector a, Vector b) {return a.length2()<b.length2();}
	        };
	        
	        struct compareX
	        {
		        bool operator()(Vector a, Vector b) {return a.x<b.x;}
	        };
	        
	        struct compareY
	        {
		        bool operator()(Vector a, Vector b) {return a.y<b.y;}
	        };

	        struct compareZ
	        {
		        bool operator()(Vector a, Vector b) {return a.z<b.z;}
	        };
	        
	        class compareDistance
	        {
		        public:
		        	compareDistance(Vector p){point = p;}
		        	
		        	bool operator()(Vector a, Vector b) {return (a-point).length2() < (b-point).length2();}
		        	
		        private:
		        	Vector point;
	        };
        }
		
		//Non-Member Functions:
			float Random(float min, float max);
		        //--Random number generator
		
		    Vector VRandom(float length);
		    	//--Returns a random Vector of the specified length
		
		    Vector VInt(const Vector &v);
		    	//Returns an int-ified Vector
		
			Vector Midpoint(const Vector &v1, const Vector &v2);
				//--Midpoint of the two Vectors
		
			Vector Projection(const Vector &v1, const Vector &v2);
				//--Projection of v1 onto v2
		
			Vector Perpendicular(const Vector &v1, const Vector &v2);
				//--Component of v1 that is perpendicular to v2
		
			float Determinant(const Vector &x, const Vector &y, const Vector &z);
				//--Calculates the determinant of the matrix[ x.X() y.X() z.X() ]
				//											[ x.Y() y.Y() z.Y() ]
				//											[ x.Z() y.Z() z.Z() ]
		
			Vector Convert(const Vector &v,
		    				const Vector &x1, const Vector &y1, const Vector &z1,
							const Vector &x2,const Vector &y2, const Vector &z2);
				//--Converts v from coordinate system x1,y1,z1
				//	 to system x2,y2,z2 where all coordinate axes respresent
				//	 unit Vectors
		
		#define XY 0
		#define XZ 1
		#define YX 2
		#define YZ 3
		#define ZX 4
		#define ZY 5
		
		        float EvalLine(float test, Vector point, Vector dir, int parm);
		                //Given a parametric line defined by (x,y,z)(t) = point + t * dir
		                // and parm=<var1><var2>, return <var2> for a given <var1>
	}
}

#endif
