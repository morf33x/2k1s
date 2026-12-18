#include "GreensVegetable.h"
#include <stdexcept>

GreensVegetable::GreensVegetable(
	const std::string& name,
	const double purchasePrice,
	const double salePrice,
	const double totalQuantity,
	const double spoiledQuantity,
	const std::chrono::year_month_day& arrivalDate,
	const int bunchWeightGrams,
	const bool requiresRefrigeration)
	: Vegetable(name, purchasePrice, salePrice, totalQuantity, spoiledQuantity, arrivalDate)
	, bunchWeightGrams(bunchWeightGrams)
	, requiresRefrigeration(requiresRefrigeration)
{
	if (bunchWeightGrams <= 0)
	{
		throw std::invalid_argument("Вес пучка должен быть больше нуля");
	}
}

int GreensVegetable::getBunchWeightGrams() const
{
	return bunchWeightGrams;
}

bool GreensVegetable::isRefrigerationRequired() const
{
	return requiresRefrigeration;
}

std::string GreensVegetable::getCategory() const
{
	return "Свежая зелень";
}

std::string GreensVegetable::getPackagingInfo() const
{
	return "пучки по " + std::to_string(bunchWeightGrams) + " г"
		+ (requiresRefrigeration ? " (хранить в холодильнике)" : " (комнатная температура)");
}

std::string GreensVegetable::getUnit() const
{
	return "пуч.";
}