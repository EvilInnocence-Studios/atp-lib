#ifndef atc_awe_function_h
#define atc_awe_function_h

#include "value.hpp"

#include "boost/shared_ptr.hpp"

#define FUNCTION(func) class func : public Function{public: Value call(VirtualMachine* context);}

namespace ATC
{
	namespace AWE
	{
		class VirtualMachine;
		class Value;

		class Function
		{
			public:
				virtual Value call(VirtualMachine* context) = 0;
		};

		namespace Functions
		{
			class ValueFunc : public Function
			{
				public:
					ValueFunc(Value val);

					Value call(VirtualMachine* context);

				private:
					Value m_val;
			};

			FUNCTION(Add);
			FUNCTION(Sub);
			FUNCTION(Mul);
			FUNCTION(Div);
			FUNCTION(Pow);
			FUNCTION(Abs);
			FUNCTION(Perlin);
			FUNCTION(RandPerlin);
			FUNCTION(Noise);
			FUNCTION(RandNoise);
			FUNCTION(Fade);

			FUNCTION(Sin);
			FUNCTION(Cos);
			FUNCTION(Tan);
			FUNCTION(Asin);
			FUNCTION(Acos);
			FUNCTION(Atan);

			FUNCTION(Sqrt);
			FUNCTION(Exp);
			FUNCTION(Log);
			FUNCTION(Min);
			FUNCTION(Max);
			FUNCTION(Sign);
			FUNCTION(Floor);

			FUNCTION(LessThan);
			FUNCTION(GreaterThan);
			FUNCTION(LessThanOrEqual);
			FUNCTION(GreaterThanOrEqual);
			FUNCTION(Equal);
			FUNCTION(NotEqual);
			FUNCTION(And);
			FUNCTION(Or);
			FUNCTION(Not);

			FUNCTION(Vector);
			FUNCTION(VectorAdd);
			FUNCTION(VectorSub);
			FUNCTION(VectorDot);
			FUNCTION(VectorCross);
			FUNCTION(VectorMag);
			FUNCTION(VectorMagSquared);
			FUNCTION(VectorPerlin);
			FUNCTION(VectorNoise);
			FUNCTION(VectorFade);
			FUNCTION(VectorFloatMul);
			FUNCTION(VectorFloatDiv);
			FUNCTION(FloatVectorMul);

			FUNCTION(Set);
		}
	}
}

#endif