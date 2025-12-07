#pragma once

//#include "Jellybunny/Math/Constants.h"
#include "Jellybunny/Math/Vector2.h"
#include "Jellybunny/Math/Vector3.h"
#include "Jellybunny/Math/Vector4.h"
#include "Jellybunny/Math/Quaternion.h"
#include "Jellybunny/Math/Matrix.h"

// goddamn it windows!
#undef near
#undef far

namespace Jellybunny
{
	static class Math
	{
	public:
		static mat4 CreateRotationMatrix(const quat& quat);
		static mat4& Rotate(const mat4& mat, const quat& quat);
		static mat4 MakeOrthographic(
			const float left, const float right,
			const float bottom, const float top,
			const float near, const float far);
		static mat4 MakePerspective(
			const float fov, const float aspectRatio,
			const float near, const float far);
	};
}