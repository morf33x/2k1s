#include "Exercise.h"
#include <cmath>
#include <stdexcept>

namespace miit::algebra
{
	Exercise::Exercise(Matrix<int>& mat, const Generator& gen)
		: matrix(mat), generator(gen)
	{
		this->matrix.fill(this->generator);
	}

	int Exercise::maxAbsolute() const
	{
		const size_t rows = matrix.rowsCount();
		const size_t cols = matrix.columnsCount();

		if (rows == 0 || cols == 0)
		{
			throw std::invalid_argument("Матрица пустая");
		}

		size_t maxR = 0;
		size_t maxC = 0;
		for (size_t i = 0; i < rows; i++)
		{
			for (size_t j = 0; j < cols; j++)
			{
				if (std::abs(matrix[i][j]) > std::abs(matrix[maxR][maxC]))
				{
					maxR = i;
					maxC = j;
				}
			}
		}
		return matrix[maxR][maxC];
	}
}
