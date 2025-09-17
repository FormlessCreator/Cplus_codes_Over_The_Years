#include "AppClass.h"
void Application::InitVariables(void)
{
	//Message for the App
	
	m_pCameraMngr->SetPositionTargetAndUpward(
		vector3(35.0f, 0.0f, 35.0f), vector3(), AXIS_Y);//Set Camera position
	
	//Models to load
	m_pMyEntityMngr = EntityManager::GetInstance();

	uint uCount = 1000;

	m_sToPrint = std::to_string(uCount) + " objects!";
	for (uint i = 0; i < uCount; i++)
	{
		m_pMyEntityMngr->AddEntity("Minecraft\\Cube.obj", "Cube");
		vector3 v3Position = vector3(glm::sphericalRand(14.0f));

		m_pMyEntityMngr->AddDimension(-1, i);

		m_pMyEntityMngr->SetModelMatrix(glm::translate(v3Position), -1);
	}

	// Create an entity pointer to hold the current entity in the entity manager.
	Entity* currentEntity = nullptr;

	// Create a rigid body pointer to extract the rigidbody from the entity model.
	RigidBody* currentRb = nullptr;

	// Create a vector3 list that holds the min and max global vector3 points.
	std::vector<vector3> maxAndMinPointsOfAllRbModels;

	// Using a for loop and the number of entities models.
	for (uint i = 0; i < uCount; i++)
	{
		// Get the current entity model in the entity manager.
		currentEntity = m_pMyEntityMngr->GetEntity(i);

		// Get the rigidbody of the current model.
		currentRb = currentEntity->GetRigidBody();

		// Get the current rigid body max and min global point
		// and push it to the vector3 list.
		maxAndMinPointsOfAllRbModels.push_back(currentRb->GetMinGlobal());
		maxAndMinPointsOfAllRbModels.push_back(currentRb->GetMaxGlobal());
	}

	// Create a new rigid body that uses the list of points to create a new rigid body.
	RigidBody newRb = RigidBody(maxAndMinPointsOfAllRbModels);

	// Get and set the position to the global center of the new rigid body.
	m_v3Position = newRb.GetCenterGlobal();
	
	// Get and set the size and to the halfwidth times two of the new rigid body.
	m_v3Size = newRb.GetHalfWidth() * 2.0f;

	// Realease the memory of the the entity and rigidbody pointer.
	currentEntity = nullptr;
	currentRb = nullptr;
}
void Application::Update(void)
{
	m_pSystem->Update();//Update the system
	ArcBall();//Is the arcball active?
	CameraRotation(); //Is the first person camera active?

	//Add plane to the left
	m_pModelMngr->AddWireCubeToRenderList(glm::translate(m_v3Position) *
		glm::scale(m_v3Size), C_RED);

	//Add the model matrix to the entities
	m_pMyEntityMngr->Update();
	
	//Render the entieies
	//-1 means all of the entities
	m_pMyEntityMngr->AddEntityToRenderList(-1, true);
	
	m_pEntityMngr->Update(); //Update Entity Manager (the one in the system)
	m_pEntityMngr->AddEntityToRenderList(-1); //Add objects to render list
}
void Application::Display(void)
{
	ClearScreen(); // Clear the screen
	m_pModelMngr->AddSkyboxToRenderList(); // draw a skybox
	m_uRenderCallCount = m_pModelMngr->Render(); //render list call
	m_pModelMngr->ClearRenderList(); //clear the render list
	DrawGUI(); //draw gui
	m_pWindow->display(); //end the frame (swap front and back buffers)
}
void Application::Release(void)
{
	//Release the memory of the Rigid Body
	m_pMyEntityMngr->ReleaseInstance();

	ShutdownGUI();//release GUI
}