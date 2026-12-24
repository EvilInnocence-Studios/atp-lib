#ifndef MATH_MATRIX
#define MATH_MATRIX

#include <vector>
#include <exception>

#include <math.h>
#include <iostream>

#include "vector.hpp"

namespace ATC
{
	namespace Math
	{
		class Matrix
		{
			public:
				class Exception : public std::exception{};
				class MismatchedDimensions : public Exception{};
				class SingularMatrix : public Exception{};
				class NonInvertibleMatrix : public Exception{};
				class NonSquareMatrix : public Exception{};
				class SubscriptOutOfRange : public Exception{};

				Matrix(unsigned int rows, unsigned int cols);
				Matrix(const Matrix& src);
				~Matrix();
				
				float& operator()(unsigned int row, unsigned int col);
				float operator()(unsigned int row, unsigned int col) const;
				unsigned int offset(unsigned int row, unsigned int col) const;
				
				unsigned int rows() const;
				unsigned int cols() const;
				void resize(unsigned int rows, unsigned int cols);
				
				void assertSameSize(const Matrix& other) const;
				
				//Operators
				const Matrix operator+(const Matrix& other) const;
				Matrix& operator+=(const Matrix& other);
				
				const Matrix operator-(const Matrix& other) const;
				Matrix& operator-=(const Matrix& other);
				
				const Matrix operator*(const Matrix& other) const;
				Matrix& operator*=(const Matrix& other);
				const Matrix operator*(const float d) const;
				Matrix& operator*=(const float d);
				
				const Matrix operator/(const Matrix& other) const;
				Matrix& operator/=(const Matrix& other);
				const Matrix operator/(const float d) const;
				Matrix& operator/=(const float d);
				
				Matrix& operator=(const Matrix& other);

				void populate(std::vector<float> values);
				
				//Functions
				Matrix transpose() const;
				Matrix inverse() const;
				float determinant() const;
				float cofactor(unsigned int row, unsigned int col) const;
				Matrix cofactorMatrix() const;

				//Simultaneous equations solving
				Matrix solve(Matrix values);
			
			private:
				void clear();

				enum DataDirection {ROW_COL,COL_ROW};
			
				std::vector<float> m_data;
				unsigned int m_rows,m_cols;
				DataDirection m_dir;
		};
	}
}

#endif
