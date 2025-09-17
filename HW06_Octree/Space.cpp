#include "Space.h"
using namespace RTSG;
//  Space
uint Space::m_uSpaceCount = 0;
uint Space::m_uMaxLevel = 3;
uint Space::m_uIdealEntityCount = 5;
Space::Space(uint a_uMaxLevel, uint a_uIdealEntityCount)
{
	/*
	* This constructor is meant to be used ONLY on the root Space, there is already a working constructor
	* that will take a size and a center to create a new space
	*/

	Init();//Init the default values

	m_uSpaceCount = 0;
	m_uID = m_uSpaceCount;

	m_uMaxLevel = a_uMaxLevel;

	m_uIdealEntityCount = m_uIdealEntityCount;

	//create a rigid body that encloses all the objects in this octant, if necessary you will need
	//to subdivide the octant based on how many objects are in it already an how many you IDEALLY
	//want in it, remember each subdivision will create 8 children for this octant but not all children
	//of those children will have children of their own.

	// Question:
	// Is this method using the private counstructor, subdivide, containsAtLeast and assign to entities
	// for the space assigning?


	// Create an entity to hold the current entity.
	Entity* entityHolder;

	// Create rigidbosy to hold enties rigidbodies.
	RigidBody* entityRb;

	// If the m_space count is 0.
	if (m_uSpaceCount == 0)
	{
		// Get the number of objects and check if they
		
	}

	std::vector<vector3> lMinMax; //Will hold all of the Min and Max vectors each Bounding Object
	
	// Get all the entity count.
	uint totalNOfEntities = m_pEntityMngr->GetEntityCount();

	// For all the entities.
	for (uint i = 0; i < totalNOfEntities; i++)
	{
		// Get the current entity.
		entityHolder = m_pEntityMngr->GetEntity(i);

		// Get the rigidbody of the entity.
		entityRb = entityHolder->GetRigidBody();

		// Get the max and min global of the entity rigid body.
		// And push to the lMinMax vector3 list.
		lMinMax.push_back(entityRb->GetMaxGlobal());
		lMinMax.push_back(entityRb->GetMinGlobal());
	}

	//make a new rigid body around the objects
	m_pRigidBody = new RigidBody(lMinMax);
	
	//Increment the Space count on each Space created
	m_uSpaceCount++;
	
	//Subdivide the space based on the arguments
	Subdivide();
		
	//Once the tree is constructed check what entity corresponds to what Space
	AssignIDstoEntities();

	// Safe delete rigid body.
	entityRb = nullptr;
}
//Private constructor
Space::Space(vector3 a_v3Center, vector3 a_v3Size)
{
	//This can only be applied to children not the root
	//This constructor only takes the center and the size not the entities
	if (m_uSpaceCount < 1)
		return;

	//Will create the Space object based on the center and size but will not construct children
	Init();
	std::vector<vector3> lMinMax;

	// Using the V_3 center and size of the rigidbody given.
	// Get the min and max space values.
	vector3 min = a_v3Center - (a_v3Size / 2.0f);
	vector3 max = a_v3Center + (a_v3Size / 2.0f);

	lMinMax.push_back(min);//Min value .
	lMinMax.push_back(max);//Max value.

	m_pRigidBody = new RigidBody(lMinMax);
	m_uID = m_uSpaceCount;//ID of the current Space
	m_uSpaceCount++;//Increment the count of the Spaces
}
bool Space::IsColliding(uint a_uRBIndex)
{
	//Get how many objects there are in the world.
	//If the index given is larger than the number of elements in the bounding object there is no collision.
	// If the index/index number is greater the number of entities in the world.
	if (a_uRBIndex >= m_pEntityMngr->GetEntityCount())
	{
		return false;
	}
	
	// As the Octree will never rotate or scale this collision is as easy as an Axis Alligned Bounding Box.
	// Get the entity from the entity manager using the index.
	Entity* indexEntity = m_pEntityMngr->GetEntity(a_uRBIndex);

	// Get the rigidbody of the entity.
	RigidBody* entityRb = indexEntity->GetRigidBody();
	
	//Get all vectors in global space (the octant ones are already in Global).
	// return true; // for the sake of startup code
	
	// Check if the space rigidbody is colliding with the entity rigidbody.
	return m_pRigidBody->IsColliding(entityRb, false);
}
bool Space::ContainsAtLeast(uint a_nEntities)
{
	//This method will count how many entities are contained in the current Space.
	uint nOfEntitiesInThisSpace = 0;
	uint nOfTotalEntities = m_pEntityMngr->GetEntityCount();
	
	// Using a for loop count the entities in this current space.
	// Using the Iscolliding and total numbers of entities.
	for (uint i = 0; i < nOfTotalEntities; i++)
	{
		// If it is colliding with this space.
		if (IsColliding(i))
		{
			// Increase the count of entities in this space by 1.
			nOfEntitiesInThisSpace++;
		}
	}

	//if there are at least a_nEntities return true.
	
	/* If the number of entities in this space is equal or greater 
	 * than the given number of entities return true. */
	if (nOfEntitiesInThisSpace >= a_nEntities)
	{
		return true;
	}

	// Else return false.
	return false;
}
void Space::Subdivide(void)
{
	//For this method IF YOU HAVE NOT REACHED the maximum level
	//you want to subdivide the current Space into 8 children
	//Then divide the children if that child has more than the
	//ideal count of entities.
	
	// If the current level of this space is greater or equal to
	// the current max space level.
	if (m_uLevel >= m_uMaxLevel)
	{
		// End the method.
		return;
	}

	// If the space have been subdivided or has children already.
	// Do not subdivide the space.
	if (m_uChildren != 0)
	{
		// End the method.
		return;
	}

	/* If the current level of this node is not the maximum level 
	 * you can subdivide the spaces to 8. */
	// Assign 8 for the number of children space.
	m_uChildren = 8;
	
	// Copied and pasted the already made subdvision from PE 15 with corrected code.
	//each child will be the same size, the parents divided by how many we need
	vector3 v3ChildrenSize = m_pRigidBody->GetHalfWidth() * 2.0f;
	v3ChildrenSize.x /= 2.0f;
	v3ChildrenSize.y /= 2.0f;
	v3ChildrenSize.z /= 2.0f;
	//The center of each children will be at different positions
	vector3 v3ChildrenCenter = v3ChildrenSize / 2.0f;
	/*
	* We will iterate from left to right, bottom to top, front to back
	*/
	uint index = 0;
	vector3 v3ParentMin = m_pRigidBody->GetMinGlobal();
	vector3 v3CurrentPosition = v3ParentMin + v3ChildrenCenter;
	for (uint z = 0; z < 2; z++)
	{
		for (uint y = 0; y < 2; y++)
		{
			for (uint x = 0; x < 2; x++)
			{
				m_pChild[index] = new Space(v3CurrentPosition, v3ChildrenSize);
				m_pChild[index]->m_uLevel = m_uLevel + 1;

				// If the ideal count of entities of the child is ideal
				// subdivide the child recursively.
				if (m_pChild[index]->ContainsAtLeast(m_uIdealEntityCount))
				{
					m_pChild[index]->Subdivide();
				}

				v3CurrentPosition.x += v3ChildrenSize.x;
				index++;
			}
			v3CurrentPosition.x = v3ParentMin.x + v3ChildrenCenter.x;
			v3CurrentPosition.y += v3ChildrenSize.y;
		}
		v3CurrentPosition.x = v3ParentMin.x + v3ChildrenCenter.x;
		v3CurrentPosition.y = v3ParentMin.y + v3ChildrenCenter.y;
		v3CurrentPosition.z += v3ChildrenSize.z;
	}

}
void Space::AssignIDstoEntities(void)
{
	//Traverse the tree and on leafs check for all entities
	// Using a for loop check all children spaces in the root.
	for (uint i = 0; i < m_uChildren; i++)
	{
		// Find all chidren spaces recursively.
		m_pChild[i]->AssignIDstoEntities();
	}

	// If the child space is a leaf space.
	if (IsLeaf())
	{
		// Get all the current entity in the root space.
		uint tNumberOfEntities = m_pEntityMngr->GetEntityCount();

		// Using a for loop.
		for (uint i = 0; i < tNumberOfEntities; i++)
		{
			/* For each entity check if they are colliding with the
			 * leaf node space. */
			if (IsColliding(i))
			{
				//that are colliding with the current Space, then use
				//m_pEntityMngr->AddDimension(nIndex, m_uID); so the
				//entity knows they belong to this space/dimension/Space
				
				// Add the leaf space dimension to the entity dimensions.
				m_pEntityMngr->AddSpace(i, m_uID);
			}
		}
	}
}
#pragma region DOES NOT NEED CHANGES
void Space::Init(void)
{
	m_uID = 0;
	m_uLevel = 0;
	m_uChildren = 0;

	m_pRigidBody = nullptr;
	m_pChild[8] = { nullptr };

	m_pModelMngr = ModelManager::GetInstance();
	m_pEntityMngr = EntityManager::GetInstance();
}
void Space::Swap(Space& other)
{
	std::swap(m_uID, other.m_uID);
	std::swap(m_uLevel, other.m_uLevel);
	std::swap(m_uChildren, other.m_uChildren);

	std::swap(m_pRigidBody, other.m_pRigidBody);
	for (uint uChild = 0; uChild < m_uChildren; uChild++)
	{
		m_pChild[uChild] = other.m_pChild[uChild];
	}

	m_pModelMngr = ModelManager::GetInstance();
	m_pEntityMngr = EntityManager::GetInstance();
}
void Space::Release(void)
{
	//recursive behavior, get to the children first then release root
	for (uint nChild = 0; nChild < m_uChildren; nChild++)
	{
		m_pChild[nChild]->Release();
	}
	//Once a Leaf is reach release its content
	SafeDelete(m_pRigidBody);
	
	for (uint nChild = 0; nChild < m_uChildren; nChild++)
	{
		if (m_pChild[nChild] != nullptr)
		{
			delete m_pChild[nChild];
			m_pChild[nChild] = nullptr;
		}
	}

	m_uChildren = 0;

	//at root make sure to release the entity manager
	if (m_uLevel == 0)
	{
		uint uCount = m_pEntityMngr->GetEntityCount();
		for (uint i = 0; i < uCount; i++)
		{
			Entity* pEntity = m_pEntityMngr->GetEntity(i);
			pEntity->ClearSpaceSet();
		}
	}
}
//The big 3
Space::Space(Space const& other)
{
	m_uID = other.m_uID;
	m_uLevel = other.m_uLevel;
	m_uChildren = other.m_uChildren;
	
	m_pRigidBody = other.m_pRigidBody;
	for (uint uChild = 0; uChild < m_uChildren; uChild++)
	{
		m_pChild[uChild] = other.m_pChild[uChild];
	}

	m_pModelMngr = ModelManager::GetInstance();
	m_pEntityMngr = EntityManager::GetInstance();
}
Space& Space::operator=(Space const& other)
{
	if (this != &other)
	{
		Release();
		Init();
		Space temp(other);
		Swap(temp);
	}
	return *this;
}

void Space::Display(uint a_nIndex)
{
	//If a value larger than the count of Spaces is sent render all
	if (a_nIndex > m_uSpaceCount)
	{
		Display();
		return;
	}

	//Traverse the children
	for (uint uChild = 0; uChild < m_uChildren; uChild++)
	{
		if (m_pChild[uChild])
		{
			m_pChild[uChild]->Display(a_nIndex);//recursive behavior
		}
	}

	//Once the specified index is found, render it
	if (m_uID == a_nIndex)
	{
		vector3 v3Center = m_pRigidBody->GetCenterGlobal();
		vector3 v3Size = m_pRigidBody->GetHalfWidth() * 2.0f;
		//render the wire cube
		m_pModelMngr->AddSpecialToRenderList(
			RTSG::eBTX_SPECIALMODEL::CUBEWHITE,
			glm::translate(v3Center) * glm::scale(v3Size));
	}
}
void Space::Display()
{
	//Traverse the children
	for (uint uChild = 0; uChild < m_uChildren; uChild++)
	{
		if (m_pChild[uChild])
		{
			m_pChild[uChild]->Display(); //recursive behavior
		}
	}

	//Render the space
	vector3 v3Center = m_pRigidBody->GetCenterGlobal();
	vector3 v3Size = m_pRigidBody->GetHalfWidth() * 2.0f;
	//render the wire cube
	m_pModelMngr->AddSpecialToRenderList(
		RTSG::eBTX_SPECIALMODEL::CUBEWHITE,
		glm::translate(v3Center) * glm::scale(v3Size));
}
Space::~Space() { Release(); };
//Accessors
vector3 Space::GetCenterGlobal(void) { return m_pRigidBody->GetCenterGlobal(); }
vector3 Space::GetMinGlobal(void) { return m_pRigidBody->GetMinGlobal(); }
vector3 Space::GetMaxGlobal(void) { return m_pRigidBody->GetMaxGlobal(); }
bool Space::IsLeaf(void) { return m_uChildren == 0; } //Is it childless?
uint Space::GetSpaceCount(void) { return m_uSpaceCount; }
#pragma endregion