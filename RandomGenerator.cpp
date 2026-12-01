#include "RandomGenerator.h"
#include <stdexcept>

miit::algebra::RandomGenerator::RandomGenerator(const int min, const int max)
{
	if (min > max)
	{
		throw std::invalid_argument("Минимум не может быть больше максимума");
	}
	this->generator = std::mt19937(std::random_device{}());
	this->distribution = std::uniform_int_distribution<int>(min, max);
}

int miit::algebra::RandomGenerator::generate() const
{
	return this->distribution(this->generator);
}
