#include "vector.hpp"

#define _USE_MATH_DEFINES
#include <math.h>
#include <stdlib.h>

#include "atc/string.hpp"

namespace ATC
{
	namespace Math
	{
		Vector Vector::Null(0,0,0);
		Vector Vector::X_AXIS(1,0,0);
		Vector Vector::Y_AXIS(0,1,0);
		Vector Vector::Z_AXIS(0,0,1);

		Vector::Vector(void)
		{
			x=0.0;
			y=0.0;
			z=0.0;
		}
		
		Vector::Vector(float x1, float y1, float z1)
		{
			x=x1;
			y=y1;
			z=z1;
		}
		
		Vector::Vector(std::string strVal)
		{
			std::vector<std::string> parts = ATC::String::explode(",", ATC::String::str_replace(ATC::String::str_replace(strVal, ">",""), "<",""));
			x = ATC::String::fromString<float>(parts[0]);
			y = ATC::String::fromString<float>(parts[1]);
			z = ATC::String::fromString<float>(parts[2]);
		}

		Vector VInt(const Vector &v)
		{
		    Vector temp;
		    temp.x=(float)((int)(v.x));
		    temp.y=(float)((int)(v.y));
		    temp.z=(float)((int)(v.z));
		    return temp;
		}
		//-------------------------------------------------------------------//
		
		//--Dot Product--//
		float operator *(const Vector &v1,const Vector &v2)
		{
			return(v1.x*v2.x + v1.y*v2.y + v1.z*v2.z);
		}
		
		//--Cross Product--//
		Vector operator ^(const Vector &v1,const Vector &v2)
		{
			Vector temp;
		
			temp.x=v1.y*v2.z - v1.z*v2.y;
			temp.y=v1.z*v2.x - v1.x*v2.z;
			temp.z=v1.x*v2.y - v1.y*v2.x;
			return temp;
		}
		
		Vector& Vector::operator =(const Vector &v)
		{
			x=v.x;
			y=v.y;
			z=v.z;
			return *this;
		}
		
		Vector operator *(const Vector &v, float d)
		{
			Vector temp;
		
			temp.x=v.x*d;
			temp.y=v.y*d;
			temp.z=v.z*d;
			return temp;
		}
		
		Vector operator *(float d, const Vector &v)
		{
			Vector temp;
		
			temp.x=v.x*d;
			temp.y=v.y*d;
			temp.z=v.z*d;
			return temp;
		}
		
		Vector operator /(const Vector &v, float d)
		{
			Vector temp;
		
		    temp.x=v.x/d;
		    temp.y=v.y/d;
		    temp.z=v.z/d;
		    return temp;
		}
		
		Vector& Vector::operator /=(float d)
		{
			x/=d;
			y/=d;
			z/=d;
			return *this;
		}
		
		Vector& Vector::operator *=(float d)
		{
			x*=d;
			y*=d;
			z*=d;
			return *this;
		}
		
		Vector operator -(const Vector &v1,const Vector &v2)
		{
			Vector temp;
		
			temp.x=v1.x - v2.x;
			temp.y=v1.y - v2.y;
			temp.z=v1.z - v2.z;
			return temp;
		}
		
		Vector& Vector::operator -=(const Vector &v)
		{
			x-=v.x;
			y-=v.y;
			z-=v.z;
			return *this;
		}
		
		Vector operator +(const Vector &v1,const Vector &v2)
		{
			Vector temp;
		
			temp.x=v1.x + v2.x;
			temp.y=v1.y + v2.y;
			temp.z=v1.z + v2.z;
			return temp;
		}
		
		Vector& Vector::operator +=(const Vector &v)
		{
			x+=v.x;
			y+=v.y;
			z+=v.z;
			return *this;
		}
		
		bool operator ==(const Vector &v1, const Vector &v2)
		{
			return fabs((v1-v2).length()) < 0.0000001;
		}
		
		bool operator !=(const Vector &v1, const Vector &v2)
		{
			return !(v1==v2);
		}
		
		//---------------------------------------------------------------------//
		
		float Random(float min, float max)
		{
			return (float)rand()/(float)RAND_MAX*(max-min)+min;
		}
		
		//--Random unit Vectors--//
		//-------IMPROVE!-------//
		Vector VRandom(float length)
		{
		 Vector temp;
		 float theta1,theta2;
		
		 //Random direction
		 theta1=Random(0.0,2.0f*M_PI);
		 theta2=Random(-M_PI/2.0f,M_PI/2.0f);
		
		 //Set the components
		 temp.x=cos(theta1)*cos(theta2);
		 temp.y=sin(theta2);
		 temp.z=sin(theta1)*cos(theta2);
		 return temp*length;
		}
		
		
		Vector Midpoint(const Vector &v1,const Vector &v2)
		{
			return (v1+v2)/2.0;
		}
		
		Vector Projection(const Vector &v1, const Vector &v2)
		{
			return ((v1*v2)/v2.length2())*v2;
		}
		
		Vector Perpendicular(const Vector &v1, const Vector &v2)
		{
			return v1-Projection(v1,v2);
		}
		
		Vector Vector::normalize() const
		{
			if(length() > 0.0f)
		    	        return (*this)/length();
		        else
		    	        return (*this);
		}
		
		Vector Vector::rotate(const Vector &axis, float angle) const
		{
			Vector temp=*this;
			if(axis.length2() < 0.00000000001) return temp;

			Vector proj=Projection(temp,axis);
			Vector right=temp-proj;
			Vector up=(axis^right).normalize();
			up=right.length()*sin(angle)*up;
			right=cos(angle)*right;
			temp=up+right+proj;
			return temp;
		}

		Vector Vector::rotateTo(const Vector goal, float amount) const
		{
			return rotate((*this)^goal,acos((*this)*goal)*amount);
		}

		float Vector::theta()
		{
			return acos(normalize().z);
		}

		float Vector::psi()
		{
			return atan2(normalize().y,normalize().x);
		}
		
		float Determinant(const Vector &X, const Vector &Y, const Vector &Z)
		{
			return (X.x*Y.y*Z.z + X.z*Y.x*Z.y + X.y*Y.z*Z.x)
		          -(X.z*Y.y*Z.x + X.x*Y.z*Z.y + X.y*Y.x*Z.z);
		}
		
		Vector Convert(const Vector &v,
							const Vector &x1, const Vector &y1, const Vector &z1,
							const Vector &x2, const Vector &y2, const Vector &z2)
		{
			Vector temp;
			Vector absolute;
			float determinant;
		
			absolute=v.x*x1+v.y*y1+v.z*z1;
			determinant=Determinant(x2,y2,z2);
			if(determinant==0.0) return Vector::Null;
			temp.x=Determinant(absolute,y2,z2)/determinant;
			temp.y=Determinant(x2,absolute,z2)/determinant;
			temp.z=Determinant(x2,y1,absolute)/determinant;
		
			return temp;
		}

		std::string Vector::toString(std::string brackets, std::string sep) const
		{
			return brackets.substr(0,1)
				+ ATC::String::toString<>(x) + sep
				+ ATC::String::toString<>(y) + sep
				+ ATC::String::toString<>(z) + brackets.substr(1,1);
		}
		
		Vector Vector::fromString(std::string s, std::string sep)
		{
			s = ATC::String::trim(s);
			std::vector<std::string> parts = ATC::String::explode(sep, s.substr(1, s.length() - 2));
			return Vector(
				ATC::String::fromString<float>(ATC::String::trim(parts[0])),
				ATC::String::fromString<float>(ATC::String::trim(parts[1])),
				ATC::String::fromString<float>(ATC::String::trim(parts[2]))
			);
		}

		std::ostream& operator<<(std::ostream &out, const Vector &v)
		{
			out << v.toString();
			return out;
		}
		
		float EvalLine(float test, Vector point, Vector dir, int parm)
		{
		        float xi,yi,dx,dy;
		
		        switch(parm)
		        {
		                case XY:        xi=point.x; yi=point.y; dx=dir.x; dy=dir.y; break;
		                case XZ:        xi=point.x; yi=point.z; dx=dir.x; dy=dir.z; break;
		                case YX:        xi=point.y; yi=point.x; dx=dir.y; dy=dir.x; break;
		                case YZ:        xi=point.y; yi=point.z; dx=dir.y; dy=dir.z; break;
		                case ZX:        xi=point.z; yi=point.x; dx=dir.z; dy=dir.x; break;
		                case ZY:        xi=point.z; yi=point.y; dx=dir.z; dy=dir.y; break;
		        }
		
		        return yi+(test-xi)*dy/dx;
		}
	}
}
