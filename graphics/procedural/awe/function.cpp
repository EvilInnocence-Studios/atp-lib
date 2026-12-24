#include "function.hpp"
#include "vm.hpp"

#include "atc/graphics/procedural/perlin_noise.hpp"

namespace ATC
{
	namespace AWE
	{
		namespace Functions
		{
			ValueFunc::ValueFunc(Value val)
			{
				m_val = val;
			}

			Value ValueFunc::call(VirtualMachine* context)
			{
				return m_val;
			}

			Value Add::call(VirtualMachine* context)
			{
				return context->pop().floatVal() + context->pop().floatVal();
			}

			Value Sub::call(VirtualMachine* context)
			{
				return context->pop().floatVal() - context->pop().floatVal();
			}

			Value Mul::call(VirtualMachine* context)
			{
				return context->pop().floatVal() * context->pop().floatVal();
			}

			Value Div::call(VirtualMachine* context)
			{
				return context->pop().floatVal() / context->pop().floatVal();
			}

			Value Pow::call(VirtualMachine* context)
			{
				float base = context->pop().floatVal();
				float exp = context->pop().floatVal();
				return pow(base, exp);
			}

			Value Abs::call(VirtualMachine* context)
			{
				return fabs(context->pop().floatVal());
			}

			Value Perlin::call(VirtualMachine* context)
			{
				static ATC::Graphics::Procedural::PerlinNoise perlin;

				float x = context->pop().floatVal();
				float y = context->pop().floatVal();
				float z = context->pop().floatVal();
				return perlin(x, y, z);
			}

			Value RandPerlin::call(VirtualMachine* context)
			{
				static ATC::Graphics::Procedural::PerlinNoise perlin;
				static ATC::Math::Vector offset(ATC::Math::rand(0.0f, 100.0f), ATC::Math::rand(0.0f, 100.0f), ATC::Math::rand(0.0f, 100.0f));

				float x = context->pop().floatVal() + offset.x;
				float y = context->pop().floatVal() + offset.y;
				float z = context->pop().floatVal() + offset.z;
				return perlin(x, y, z);
			}

			Value Noise::call(VirtualMachine* context)
			{
				static ATC::Graphics::Procedural::PerlinNoise perlin;

				float x = context->pop().floatVal();
				float y = context->pop().floatVal();
				float z = context->pop().floatVal();
				int octaves = context->pop().intVal();
				float fade = context->pop().floatVal();

				ATC::Math::Vector curLoc(x, y, z);
				float curFade = 1.0f;
				float value = 0.0f;
				for(int i=0; i<octaves; i++)
				{
					value += perlin(curLoc) / curFade;
					curLoc *= 2.0f;
					curFade *= fade;
				}

				return value;
			}

			Value RandNoise::call(VirtualMachine* context)
			{
				static ATC::Graphics::Procedural::PerlinNoise perlin;
				static ATC::Math::Vector offset(ATC::Math::rand(0.0f, 100.0f), ATC::Math::rand(0.0f, 100.0f), ATC::Math::rand(0.0f, 100.0f));

				float x = context->pop().floatVal() + offset.x;
				float y = context->pop().floatVal() + offset.y;
				float z = context->pop().floatVal() + offset.z;
				int octaves = context->pop().intVal();
				float fade = context->pop().floatVal();

				ATC::Math::Vector curLoc(x, y, z);
				float curFade = 1.0f;
				float value = 0.0f;
				for(int i=0; i<octaves; i++)
				{
					value += perlin(curLoc) / curFade;
					curLoc *= 2.0f;
					curFade *= fade;
				}

				return value;
			}

			Value Fade::call(VirtualMachine* context)
			{
				float value = fabs(context->pop().floatVal());
				float pinch = context->pop().floatVal();
				float offset = context->pop().floatVal();
				float power = context->pop().floatVal();
				value = (value - offset) * pinch;
				return 1.0f / (pow(value, power) + 1.0f);
			}

			Value Sin::call(VirtualMachine* context)
			{
				return sin(context->pop().floatVal());
			}

			Value Cos::call(VirtualMachine* context)
			{
				return cos(context->pop().floatVal());
			}

			Value Tan::call(VirtualMachine* context)
			{
				return tan(context->pop().floatVal());
			}

			Value Asin::call(VirtualMachine* context)
			{
				return asin(context->pop().floatVal());
			}

			Value Acos::call(VirtualMachine* context)
			{
				return acos(context->pop().floatVal());
			}

			Value Atan::call(VirtualMachine* context)
			{
				return atan(context->pop().floatVal());
			}

			Value Sqrt::call(VirtualMachine* context)
			{
				return sqrt(context->pop().floatVal());
			}

			Value Exp::call(VirtualMachine* context)
			{
				return pow(2.718281828f, context->pop().floatVal());
			}

			Value Log::call(VirtualMachine* context)
			{
				return log(context->pop().floatVal());
			}

			Value Min::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 < val2) ? val1 : val2;
			}

			Value Max::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 > val2) ? val1 : val2;
			}

			Value Sign::call(VirtualMachine* context)
			{
				return (context->pop().floatVal() > 0) ? 1 : -1;
			}

			Value Floor::call(VirtualMachine* context)
			{
				return context->pop().intVal();
			}

			Value LessThan::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 < val2) ? 1 : 0;
			}

			Value GreaterThan::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 > val2) ? 1 : 0;
			}

			Value LessThanOrEqual::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 <= val2) ? 1 : 0;
			}

			Value GreaterThanOrEqual::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 >= val2) ? 1 : 0;
			}

			Value Equal::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 == val2) ? 1 : 0;
			}

			Value NotEqual::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 != val2) ? 1 : 0;
			}

			Value And::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 && val2) ? 1 : 0;
			}

			Value Or::call(VirtualMachine* context)
			{
				float val1 = context->pop().floatVal();
				float val2 = context->pop().floatVal();
				return (val1 || val2) ? 1 : 0;
			}

			Value Not::call(VirtualMachine* context)
			{
				return !context->pop().floatVal();
			}

			Value Vector::call(VirtualMachine* context)
			{
				float x = context->pop().floatVal();
				float y = context->pop().floatVal();
				float z = context->pop().floatVal();
				return ATC::Math::Vector(x, y, z);
			}

			Value VectorAdd::call(VirtualMachine* context)
			{
				return context->pop().vectorVal() + context->pop().vectorVal();
			}

			Value VectorSub::call(VirtualMachine* context)
			{
				return context->pop().vectorVal() - context->pop().vectorVal();
			}

			Value VectorDot::call(VirtualMachine* context)
			{
				return context->pop().vectorVal() * context->pop().vectorVal();
			}

			Value VectorCross::call(VirtualMachine* context)
			{
				return context->pop().vectorVal() ^ context->pop().vectorVal();
			}

			Value VectorMag::call(VirtualMachine* context)
			{
				return context->pop().vectorVal().length();
			}

			Value VectorMagSquared::call(VirtualMachine* context)
			{
				return context->pop().vectorVal().length2();
			}

			Value VectorPerlin::call(VirtualMachine* context)
			{
				static ATC::Graphics::Procedural::PerlinNoise perlin;

				return perlin(context->pop().vectorVal());
			}

			Value VectorNoise::call(VirtualMachine* context)
			{
				ATC::Math::Vector val = context->pop().vectorVal();
				context->push(val.z);
				context->push(val.y);
				context->push(val.x);

				static Noise noise;
				return noise.call(context);
			}

			Value VectorFade::call(VirtualMachine* context)
			{
				ATC::Math::Vector val = context->pop().vectorVal();
				context->push(val.length());

				static Fade fade;
				return fade.call(context);
			}

			Value VectorFloatMul::call(VirtualMachine* context)
			{
				ATC::Math::Vector vVal = context->pop().vectorVal();
				float fVal = context->pop().floatVal();
				return vVal * fVal;
			}

			Value FloatVectorMul::call(VirtualMachine* context)
			{
				float fVal = context->pop().floatVal();
				ATC::Math::Vector vVal = context->pop().vectorVal();
				return vVal * fVal;
			}

			Value VectorFloatDiv::call(VirtualMachine* context)
			{
				ATC::Math::Vector vVal = context->pop().vectorVal();
				float fVal = context->pop().floatVal();
				return vVal / fVal;
			}

			Value Set::call(VirtualMachine* context)
			{
				Address address = context->pop().symbolVal();
				Value value = context->pop();
				context->set(address, value);
				return value;
			}
		}
	}
}