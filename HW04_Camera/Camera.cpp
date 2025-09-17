#include "Camera.h"
//  MyCamera
void Camera::SetPositionTargetAndUpward(vector3 a_v3Position, vector3 a_v3Target, vector3 a_v3Upward)
{
	//TODO:: replace the super call with your functionality
	//Tip: Changing any positional vector forces you to calculate new directional ones
	//super::SetPositionTargetAndUpward(a_v3Position, a_v3Target, a_v3Upward);

	//After changing any vectors you need to recalculate the MyCamera View matrix.
	//While this is executed within the parent call above, when you remove that line
	//you will still need to call it at the end of this method
	CalculateView();

	// Calculate the set position for camera.
	super::SetPosition(a_v3Position);

	// Set target for camera.
	super::SetTarget(a_v3Target);

	// Set the upward for the camera.
	super::SetUpward(a_v3Upward);
	
}
void Camera::MoveForward(float a_fDistance)
{
	//Tips:: Moving will modify both positional and directional vectors,
	//		 here we only modify the positional.
	//       The code below "works" because we wrongly assume the forward 
	//		 vector is going in the global -Z but if you look at the demo 
	//		 in the _Binary folder you will notice that we are moving 
	//		 backwards and we never get closer to the plane as we should 
	//		 because as we are looking directly at it.

	// Issue: Does not go into the target plane.
	// Fix I: Calculate or get the current target forward of the camera.
	// Get the current camara forward and multiply by the vector 3 for the distance.
	// Set the model position and target to increase in the direction of it current forward.
	m_v3Position += GetForward() * vector3(a_fDistance, a_fDistance, a_fDistance);
	m_v3Target += GetForward() * vector3(a_fDistance, a_fDistance, a_fDistance);
}
void Camera::MoveVertical(float a_fDistance)
{
	//Tip:: Look at MoveForward

	// Get the upward direction of the camera.
	// Change the upward direction of the camera position and target with the distance.
	m_v3Position += GetUpward() * vector3(a_fDistance, a_fDistance, a_fDistance);
	m_v3Target += GetUpward() * vector3(a_fDistance, a_fDistance, a_fDistance);

}
void Camera::MoveSideways(float a_fDistance)
{
	//Tip:: Look at MoveForward

	// Get the rightward direction of the camera.
	// Set the camera position and target rightward direction to change with the distance.
	m_v3Position += GetRightward() * vector3(a_fDistance, a_fDistance, a_fDistance);
	m_v3Target += GetRightward() * vector3(a_fDistance, a_fDistance, a_fDistance);

}
void Camera::CalculateView(void)
{
	//Tips:: Directional vectors will be affected by the orientation in the quaternion
	//		 After calculating any new vector one needs to update the View Matrix
	//		 Camera rotation should be calculated out of the m_v3PitchYawRoll member
	//		 it will receive information from the main code on how much these orientations
	//		 have change so you only need to focus on the directional and positional 
	//		 vectors. There is no need to calculate any right click process or connections.


	// Second, use an if conditional to check or set restriants to the angle of axis rotation.
	quaternion totalRotation;

	// Question I: Is the m_v3PitchYawRoll values in radians or in degrees? Yes, in radians.
	
	// Convert the radians to degrees and check.
	float degreeOfXRotation = glm::degrees(m_v3PitchYawRoll.x);

	// Create quaternions for x, y and z of m_v3PitchYawRoll.
	quaternion rotationX;
	quaternion rotationY;
	quaternion rotationZ;

	/* Convert the orientatation to quaternions using the current forward, 
	 * rightward and upward of the camera. */
	rotationX = glm::angleAxis(m_v3PitchYawRoll.x, GetRightward());
	rotationY = glm::angleAxis(m_v3PitchYawRoll.y, GetUpward());
	rotationZ = glm::angleAxis(m_v3PitchYawRoll.z, GetForward());

	// Issue: 
	// I fixed the issues, by setting the pitch yaw and roll v3 variable back to zero.
	m_v3PitchYawRoll = vector3(0.0f, 0.0f, 0.0f);

	// Multiply all of them to form a combined single quarternion rotation.
	// There is no need to change the z axis.
	totalRotation = rotationY * rotationX; // * rotationZ;

	// Change the current forward of the camera by rotating it to its new forward.
	m_v3Forward = glm::rotate(totalRotation, m_v3Forward);

	// Get a new target for the camera using the new forward by traslation.
	m_v3Target = m_v3Position + m_v3Forward;

	// The upward for the camera never changes so there is no need to rotate.
	// TryOut: Get the new upward using the rotation.
	// m_v3Upward = glm::rotate(totalRotation, m_v3Upward)
	
	// An issue happens when looking at the new target after moving the camera.
	/* The camara appears to "lock" in a way, and the new view feels rigid 
	 * as the target view is not fully rotational on the camera x axis. */
	// I feel that this issue arises with the none changing camera rightward,
	// as the position, forward and view all changes overtime.
	// To fix this issue, I will adjust the camera rightward with each rotation.
	m_v3Rightward = glm::rotate(totalRotation, m_v3Rightward);;
	
	// Calculate the new view matrix.
	m_m4View = glm::lookAt(m_v3Position, m_v3Target, m_v3Upward);
}
//You can assume that the code below does not need changes unless you expand the functionality
//of the class or create helper methods, etc.
void Camera::Init(vector3 a_v3Position, vector3 a_v3Target, vector3 a_v3Upward)
{
	m_bFPS = true;
	m_nMode = BTXs::eCAMERAMODE::CAM_PERSP;
	m_fFOV = 45.0f;
	m_v2NearFar = vector2(0.001f, 1000.0f);
	m_v3PitchYawRoll = vector3(0.0f);
	RTSG::SystemSingleton* pSystem = RTSG::SystemSingleton::GetInstance();
	vector2 v3WidthHeigh(	static_cast<float>(pSystem->GetWindowWidth()),
							static_cast<float>(pSystem->GetWindowHeight()));
	SetWidthAndHeightOfDisplay(v3WidthHeigh);

	return SetPositionTargetAndUpward(a_v3Position, a_v3Target, a_v3Upward);
}
void Camera::Swap(Camera& other)
{
	std::swap(m_bFPS, other.m_bFPS);

	std::swap(m_nMode, other.m_nMode);

	std::swap(m_fFOV, other.m_fFOV);

	std::swap(m_v2NearFar, other.m_v2NearFar);

	std::swap(m_v3Position, other.m_v3Position);
	std::swap(m_v3Target, other.m_v3Target);
	std::swap(m_v3Above, other.m_v3Above);

	std::swap(m_v3Forward, other.m_v3Forward);
	std::swap(m_v3Upward, other.m_v3Upward);
	std::swap(m_v3Rightward, other.m_v3Rightward);

	std::swap(m_v3PitchYawRoll, other.m_v3PitchYawRoll);

	std::swap(m_m4Projection, other.m_m4Projection);
	std::swap(m_m4View, other.m_m4View);
}
void Camera::Release(void){}
//The big 3
Camera::Camera()
{
	Init(vector3(0.0f, 0.0f, 5.0f), vector3(0.0f, 0.0f, 0.0f), vector3(0.0f, 1.0f, 0.0f));
}
Camera::Camera(vector3 a_v3Position, vector3 a_v3Target, vector3 a_v3Upward)
{
	Init(a_v3Position, a_v3Target, a_v3Upward);
}
Camera::Camera(Camera const& other)
{
	m_bFPS = other.m_bFPS;

	m_nMode = other.m_nMode;

	m_fFOV = other.m_fFOV;

	m_v2NearFar = other.m_v2NearFar;

	m_v3Position = other.m_v3Position;
	m_v3Target = other.m_v3Target;
	m_v3Above = other.m_v3Above;

	m_v3Forward = other.m_v3Forward;
	m_v3Upward = other.m_v3Upward;
	m_v3Rightward = other.m_v3Rightward;

	m_v3PitchYawRoll = other.m_v3PitchYawRoll;

	m_m4Projection = other.m_m4Projection;
	m_m4View = other.m_m4View;
}
Camera& Camera::operator=(Camera const& other)
{
	if (this != &other)
	{
		Release();
		Init(other.m_v3Position, other.m_v3Target, other.m_v3Upward);
		Camera temp(other);
		Swap(temp);
	}
	return *this;
}
Camera::~Camera(){ Release(); };
//Accessors
vector3 Camera::GetPosition(void){ return m_v3Position; }
vector3 Camera::GetForward(void) { return m_v3Forward; }
vector3 Camera::GetUpward(void) { return m_v3Upward; }
vector3 Camera::GetRightward(void) { return m_v3Rightward; }
void Camera::SetForward(vector3 a_v3Input) { m_v3Forward = a_v3Input; }
void Camera::SetUpward(vector3 a_v3Input) { m_v3Upward = a_v3Input; }
void Camera::SetRightward(vector3 a_v3Input) { m_v3Rightward = a_v3Input; }
matrix4 Camera::GetViewMatrix(void){ CalculateView(); return m_m4View; }
matrix4 Camera::GetProjectionMatrix(void){ CalculateProjection(); return m_m4Projection; }
void Camera::SetNearFarPlanes(float a_fNear, float a_fFar){ m_v2NearFar = vector2(a_fNear, a_fFar); }
void Camera::SetFOV(float a_fFOV){ m_fFOV = a_fFOV; }
void Camera::SetFPS(bool a_bFPS){ m_bFPS = a_bFPS; }
void Camera::SetCameraMode(BTXs::eCAMERAMODE a_nMode){ /*Removed to simplify assignment*/ }
BTXs::eCAMERAMODE Camera::GetCameraMode(void){ return m_nMode; }
void Camera::SetPosition(vector3 a_v3Position)
{
	return SetPositionTargetAndUpward(a_v3Position, m_v3Target, m_v3Upward);
}
void Camera::SetTarget(vector3 a_v3Target)
{
	return SetPositionTargetAndUpward(m_v3Position, a_v3Target, m_v3Upward);
}
matrix4 Camera::GetMVP(matrix4 a_m4ModelToWorld)
{
	CalculateProjection();
	CalculateView();
	return m_m4Projection * m_m4View * a_m4ModelToWorld;
}
matrix4 Camera::GetVP(void)
{
	CalculateProjection();
	CalculateView();
	return m_m4Projection * m_m4View;
}
//--- Non Standard Singleton Methods
void Camera::CalculateProjection(void)
{
	RTSG::SystemSingleton* pSystem = RTSG::SystemSingleton::GetInstance();
	vector2 v3WidthHeigh(	static_cast<float>(pSystem->GetWindowWidth()),
							static_cast<float>(pSystem->GetWindowHeight()));
	SetWidthAndHeightOfDisplay(v3WidthHeigh);
	float fRatio = v3WidthHeigh.x / v3WidthHeigh.y;
	m_m4Projection = glm::perspective(m_fFOV, fRatio, m_v2NearFar.x, m_v2NearFar.y);
}

void Camera::ChangePitch(float a_fRadians)
{
	m_v3PitchYawRoll.x += a_fRadians;
}
void Camera::ChangeYaw(float a_fRadians)
{
	m_v3PitchYawRoll.y += a_fRadians;
}
void Camera::ChangeRoll(float a_fRadians)
{
	m_v3PitchYawRoll.z += a_fRadians;
}

void Camera::ResetCamera(void)
{
	m_v3PitchYawRoll = vector3(0.0f);

	m_v3Position = vector3(0.0f, 0.0f, 10.0f);
	m_v3Target = vector3(0.0f, 0.0f, 9.0f);
	m_v3Above = vector3(0.0f, 1.0f, 10.0f);

	m_v3Forward = vector3(0.0f, 0.0f, -1.0f);
	m_v3Upward = vector3(0.0f, 1.0f, 0.0f);
	m_v3Rightward = vector3(1.0f, 0.0f, 0.0f);

}
void Camera::SetWidthAndHeightOfDisplay(vector2 a_v2WidthHeight)
{
	m_fWidth = a_v2WidthHeight.x;
	m_fHeight = a_v2WidthHeight.y;
}