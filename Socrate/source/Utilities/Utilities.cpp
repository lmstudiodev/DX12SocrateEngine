#include "pch.h"
#include "Utilities.h"

namespace SOCRATE
{
	namespace Utils
	{
		UINT CalculateConstantBufferAlignment(const UINT allocation)
		{
			return (allocation + 255) & ~255;
		}
	}
}


