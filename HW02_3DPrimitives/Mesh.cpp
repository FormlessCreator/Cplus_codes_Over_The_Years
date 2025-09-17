#include "Mesh.h"

Mesh::Mesh()
{
	Init();
}

void Mesh::Init(void)
{
	m_bBinded = false;
	m_uVertexCount = 0;

	m_VAO = 0;
	m_VBO = 0;

	m_pShaderMngr = RTSG::ShaderManager::GetInstance();
}

Mesh::~Mesh() { Release(); }

void Mesh::Release(void)
{
	m_pShaderMngr = nullptr;

	if (m_VBO > 0)
		glDeleteBuffers(1, &m_VBO);

	if (m_VAO > 0)
		glDeleteVertexArrays(1, &m_VAO);

	m_lVertex.clear();
	m_lVertexPos.clear();
	m_lVertexCol.clear();
}

Mesh::Mesh(Mesh& other)
{
	m_bBinded = other.m_bBinded;

	m_pShaderMngr = other.m_pShaderMngr;

	m_uVertexCount = other.m_uVertexCount;

	m_VAO = other.m_VAO;
	m_VBO = other.m_VBO;
}

Mesh& Mesh::operator=(Mesh& other)
{
	if (this != &other)
	{
		Release();
		Init();
		Mesh temp(other);
		Swap(temp);
	}
	return *this;
}

void Mesh::Swap(Mesh& other)
{
	std::swap(m_bBinded, other.m_bBinded);
	std::swap(m_uVertexCount, other.m_uVertexCount);

	std::swap(m_VAO, other.m_VAO);
	std::swap(m_VBO, other.m_VBO);

	std::swap(m_lVertex, other.m_lVertex);
	std::swap(m_lVertexPos, other.m_lVertexPos);
	std::swap(m_lVertexCol, other.m_lVertexCol);

	std::swap(m_pShaderMngr, other.m_pShaderMngr);
}

void Mesh::AddVertexPosition(vector3 a_v3Input)
{
	m_lVertexPos.push_back(a_v3Input);
	m_uVertexCount = m_lVertexPos.size();
}

void Mesh::AddVertexColor(vector3 a_v3Input)
{
	m_lVertexCol.push_back(a_v3Input);
}

void Mesh::CompleteMesh(vector3 a_v3Color)
{
	uint uColorCount = m_lVertexCol.size();
	for (uint i = uColorCount; i < m_uVertexCount; ++i)
	{
		m_lVertexCol.push_back(a_v3Color);
	}
}

void Mesh::CompileOpenGL3X(void)
{
	if (m_bBinded)
		return;

	if (m_uVertexCount == 0)
		return;

	CompleteMesh();

	for (uint i = 0; i < m_uVertexCount; i++)
	{
		//Position
		m_lVertex.push_back(m_lVertexPos[i]);
		//Color
		m_lVertex.push_back(m_lVertexCol[i]);
	}
	glGenVertexArrays(1, &m_VAO);//Generate vertex array object
	glGenBuffers(1, &m_VBO);//Generate Vertex Buffered Object

	glBindVertexArray(m_VAO);//Bind the VAO
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);//Bind the VBO
	glBufferData(GL_ARRAY_BUFFER, m_uVertexCount * 2 * sizeof(vector3), &m_lVertex[0], GL_STATIC_DRAW);//Generate space for the VBO

	// Position attribute
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 2 * sizeof(vector3), (GLvoid*)0);

	// Color attribute
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 2 * sizeof(vector3), (GLvoid*)(1 * sizeof(vector3)));

	m_bBinded = true;

	glBindVertexArray(0); // Unbind VAO
}

void Mesh::Render(matrix4 a_mProjection, matrix4 a_mView, matrix4 a_mModel)
{

	if (!m_bBinded)
		return;

	// Use the buffer and shader
	GLuint nShader = m_pShaderMngr->GetShaderID("Basic");
	glUseProgram(nShader);

	//Bind the VAO of this object
	glBindVertexArray(m_VAO);

	// Get the GPU variables by their name and hook them to CPU variables
	GLuint MVP = glGetUniformLocation(nShader, "MVP");
	GLuint wire = glGetUniformLocation(nShader, "wire");

	//Final Projection of the Camera
	matrix4 m4MVP = a_mProjection * a_mView * a_mModel;
	glUniformMatrix4fv(MVP, 1, GL_FALSE, glm::value_ptr(m4MVP));

	//Solid
	glUniform3f(wire, -1.0f, -1.0f, -1.0f);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDrawArrays(GL_TRIANGLES, 0, m_uVertexCount);

	//Wire
	glUniform3f(wire, 1.0f, 0.0f, 1.0f);
	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	glLineWidth((GLfloat)3.0f);
	glDrawArrays(GL_TRIANGLES, 0, m_uVertexCount);

	glBindVertexArray(0);// Unbind VAO so it does not get in the way of other objects
}

void Mesh::AddTri(vector3 a_vBottomLeft, vector3 a_vBottomRight, vector3 a_vTopLeft)
{
	//C
	//| \
		//A--B
//This will make the triangle A->B->C 
	AddVertexPosition(a_vBottomLeft);
	AddVertexPosition(a_vBottomRight);
	AddVertexPosition(a_vTopLeft);
}
void Mesh::AddQuad(vector3 a_vBottomLeft, vector3 a_vBottomRight, vector3 a_vTopLeft, vector3 a_vTopRight)
{
	//C--D
	//|  |
	//A--B
	//This will make the triangle A->B->C and then the triangle C->B->D
	AddVertexPosition(a_vBottomLeft);
	AddVertexPosition(a_vBottomRight);
	AddVertexPosition(a_vTopLeft);

	AddVertexPosition(a_vTopLeft);
	AddVertexPosition(a_vBottomRight);
	AddVertexPosition(a_vTopRight);
}

void Mesh::GenerateCube(float a_fSize, vector3 a_v3Color)
{
	if (a_fSize < 0.01f)
		a_fSize = 0.01f;

	Release();
	Init();

	float fValue = a_fSize * 0.5f;
	//3--2
	//|  |
	//0--1

	vector3 point0(-fValue, -fValue, fValue); //0
	vector3 point1(fValue, -fValue, fValue); //1
	vector3 point2(fValue, fValue, fValue); //2
	vector3 point3(-fValue, fValue, fValue); //3

	vector3 point4(-fValue, -fValue, -fValue); //4
	vector3 point5(fValue, -fValue, -fValue); //5
	vector3 point6(fValue, fValue, -fValue); //6
	vector3 point7(-fValue, fValue, -fValue); //7

	//F
	AddQuad(point0, point1, point3, point2);

	//B
	AddQuad(point5, point4, point6, point7);

	//L
	AddQuad(point4, point0, point7, point3);

	//R
	AddQuad(point1, point5, point2, point6);

	//U
	AddQuad(point3, point2, point7, point6);

	//D
	AddQuad(point4, point5, point0, point1);

	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}
void Mesh::GenerateCuboid(vector3 a_v3Dimensions, vector3 a_v3Color)
{
	Release();
	Init();

	vector3 v3Value = a_v3Dimensions * 0.5f;
	//3--2
	//|  |
	//0--1
	vector3 point0(-v3Value.x, -v3Value.y, v3Value.z); //0
	vector3 point1(v3Value.x, -v3Value.y, v3Value.z); //1
	vector3 point2(v3Value.x, v3Value.y, v3Value.z); //2
	vector3 point3(-v3Value.x, v3Value.y, v3Value.z); //3

	vector3 point4(-v3Value.x, -v3Value.y, -v3Value.z); //4
	vector3 point5(v3Value.x, -v3Value.y, -v3Value.z); //5
	vector3 point6(v3Value.x, v3Value.y, -v3Value.z); //6
	vector3 point7(-v3Value.x, v3Value.y, -v3Value.z); //7

													   //F
	AddQuad(point0, point1, point3, point2);

	//B
	AddQuad(point5, point4, point6, point7);

	//L
	AddQuad(point4, point0, point7, point3);

	//R
	AddQuad(point1, point5, point2, point6);

	//U
	AddQuad(point3, point2, point7, point6);

	//D
	AddQuad(point4, point5, point0, point1);

	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}
void Mesh::GenerateCone(float a_fRadius, float a_fHeight, int a_nSubdivisions, vector3 a_v3Color)
{
	if (a_fRadius < 0.01f)
		a_fRadius = 0.01f;

	if (a_fHeight < 0.01f)
		a_fHeight = 0.01f;

	if (a_nSubdivisions < 3)
		a_nSubdivisions = 3;
	if (a_nSubdivisions > 360)
		a_nSubdivisions = 360;

	Release();
	Init();

	// Replace this with your code:
	#pragma region AddTri() Vector Vertex Reminder:
	// void AddTri(vector3 a_vBottomLeft - A , vector3 a_vBottomRight - B, vector3 a_vTopLeft - C);
	//    C
	//    | \
    //	  A--B
	#pragma endregion

	#pragma region AddQuad() Vector Vertex Reminder:
	// void Mesh::AddQuad(vector3 a_vBottomLeft - A, vector3 a_vBottomRight - B, vector3 a_vTopLeft - C, vector3 a_vTopRight - D)
	// void AddTri(vector3 a_vBottomLeft - A , vector3 a_vBottomRight - B, vector3 a_vTopLeft - C);
	// C--D
	// |  |
	// A--B
	// First triangle A->B->C and then the second triangle C->B->D.
	#pragma endregion
	
	#pragma region My New Code: Fixed cos and sin Error drawing.
	// Create a Vector(list) of vector3 vertex positions for the base circle.
	std::vector<vector3> baseCircleVertices;

	// Get the angle of the base circle.
	float angle = 360 / a_nSubdivisions;
	float currentAngle = 0.0f;

	// Create a for loop based on the number of subdivisions.
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		// Convert the first angle to radians. [ 0 degree ]
		float firstAngle = glm::radians(currentAngle);

		// Convert the next angle to radians.  [ 0 + angle degree ]
		float secondAngle = glm::radians(currentAngle + angle);

		// Create a first origin vertex.
		vector3 firstVertex = vector3(0.0f, 0.0f, 0.0f);

		// Find the x and y of the second vertex using the first angle.
		vector3 secondVertex = vector3(
			glm::cos(firstAngle) * a_fRadius,
			glm::sin(firstAngle) * a_fRadius,
			0.0f);

		// Find the x and y of the third vertex using the second angle.
		vector3 thirdVertex = vector3(
			glm::cos(secondAngle) * a_fRadius,
			glm::sin(secondAngle) * a_fRadius,
			0.0f);

		// Push all the vertices into the baseCircleVertices Vector(list).
		baseCircleVertices.push_back(firstVertex);
		baseCircleVertices.push_back(secondVertex);
		baseCircleVertices.push_back(thirdVertex);

		// Increase the current angle by the angle.
		currentAngle += angle;
	}

	// Create a number that keeps track of starting vertex for each Tri.
	uint startVertex = 0;

	/* Create a for loop that uses the baseCircleVertices to draw a base
	 * circle using the AddTri functions. */
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		// Add a base circle triangle.
		AddTri(
			baseCircleVertices[startVertex],
			baseCircleVertices[startVertex + 2],
			baseCircleVertices[startVertex + 1]);

		// Add a slant height triangle with of the above triangle.
		// Same x and y points but different z(height) point for the origin vertex.
		AddTri(
			vector3(0.0f, 0.0f, a_fHeight),
			baseCircleVertices[startVertex + 1],
			baseCircleVertices[startVertex + 2]);

		// Increase the start vertex by 3.
		startVertex += 3;
	}
	#pragma endregion

	// -------------------------------

	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}
void Mesh::GenerateCylinder(float a_fRadius, float a_fHeight, int a_nSubdivisions, vector3 a_v3Color)
{
	if (a_fRadius < 0.01f)
		a_fRadius = 0.01f;

	if (a_fHeight < 0.01f)
		a_fHeight = 0.01f;

	if (a_nSubdivisions < 3)
		a_nSubdivisions = 3;
	if (a_nSubdivisions > 360)
		a_nSubdivisions = 360;

	Release();
	Init();

	// Replace this with your code:
	#pragma region AddTri() Vector Vertex Reminder:
	// void AddTri(vector3 a_vBottomLeft - A , vector3 a_vBottomRight - B, vector3 a_vTopLeft - C);
	//    C
	//    | \
    //	  A--B
	#pragma endregion

	#pragma region AddQuad() Vector Vertex Reminder:
	// void Mesh::AddQuad(vector3 a_vBottomLeft - A, vector3 a_vBottomRight - B, vector3 a_vTopLeft - C, vector3 a_vTopRight - D)
	// void AddTri(vector3 a_vBottomLeft - A , vector3 a_vBottomRight - B, vector3 a_vTopLeft - C);
	// C--D
	// |  |
	// A--B
	// First triangle A->B->C and then the second triangle C->B->D.
	#pragma endregion

	// Find the angle of each triangles in the base and top circle.
	float angle = 360 / a_nSubdivisions;
	float currentAngle = 0.0f;

	/* Create 2 vertex3 Vector(list) that store both the top and bottom
	 * vertices of the cylinder. */
	std::vector<vector3> topCircle;
	std::vector<vector3> bottomCircle;

	// Create a for loop for the number of divisions in the circle.
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		/* Find the angle for the first 2 vertices on the same line
		 * in the triangle. */
		float firstRadii = glm::radians(currentAngle);

		// Find the angle for the third vertex in the triangle.
		float secondRadii = glm::radians(currentAngle + angle);

		/* Create a x, y, and z vector3 coordinate for each of the 3
		 * vertices in the triangle: */

		// A no value or all 0.0f values for the origin point.
		vector3 originPoint = vector3(0.0f, 0.0f, 0.0f);

		/* A x, y and z coordinate for the second vertex using the
		 * first angle and its radius. */
		vector3 secondVertex = vector3(
			glm::cos(firstRadii) * a_fRadius,
			glm::sin(firstRadii) * a_fRadius,
			0.0f);

		 /* A x, y and z coordinate for the third vertex using the
		  * second angle and its raduis. */
		vector3 thirdVertex = vector3(
			glm::cos(secondRadii) * a_fRadius,
			glm::sin(secondRadii) * a_fRadius,
			0.0f);

		// Add all 3 vertices to the topCircle vector(list).
		topCircle.push_back(originPoint);
		topCircle.push_back(secondVertex);
		topCircle.push_back(thirdVertex);

		// Increase the current angle by the angle for the next angle.
		currentAngle += angle;
	}

	/* For the bottom circle get all the vertices in the top circle and
	 * increase their z height by the height and add to the bottom circle. */
	// Using a for loop.
	for (uint loop = 0; loop < topCircle.size(); loop++)
	{
		// Add a vector3 of the current vertex plus one of different height.
		vector3 newHeightVertex =
			topCircle[loop] +
			vector3(0.0f, 0.0f, a_fHeight);

		// Add to the bottom circle vector list.
		bottomCircle.push_back(newHeightVertex);
	}

	/* Create a start loop count that increase by three after a triangle
	 * is added.*/
	uint startingVertex = 0;

	// Using a for each loop.
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		/* Draw out the top circle for each triangle vertices using
		 * AddTri. */
		AddTri(
			topCircle[startingVertex],
			topCircle[startingVertex + 2],
			topCircle[startingVertex + 1]);

		/* Draw out the bottom circle for each triangle vertices using 
		 * AddTri. */
		AddTri(
			bottomCircle[startingVertex],
			bottomCircle[startingVertex + 1],
			bottomCircle[startingVertex + 2]);


		// Increase the starting vextex by 3.
		startingVertex += 3;
	}

	// Reset starting vertex to 1.
	startingVertex = 1;

	// Using a for loop and the subdivision.
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		// Create a quad that fill a single subdivision using the top and bottom
		// circle. Starting from the bottom to the top.
		AddQuad(
			bottomCircle[startingVertex + 1],
			bottomCircle[startingVertex],
			topCircle[startingVertex + 1],
			topCircle[startingVertex]);

		// Add the starting vertex by 3.
		startingVertex += 3;
	}

	// -------------------------------

	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}
void Mesh::GenerateTube(float a_fOuterRadius, float a_fInnerRadius, float a_fHeight, int a_nSubdivisions, vector3 a_v3Color)
{
	if (a_fOuterRadius < 0.01f)
		a_fOuterRadius = 0.01f;

	if (a_fInnerRadius < 0.005f)
		a_fInnerRadius = 0.005f;

	if (a_fInnerRadius > a_fOuterRadius)
		std::swap(a_fInnerRadius, a_fOuterRadius);

	if (a_fHeight < 0.01f)
		a_fHeight = 0.01f;

	if (a_nSubdivisions < 3)
		a_nSubdivisions = 3;
	if (a_nSubdivisions > 360)
		a_nSubdivisions = 360;

	Release();
	Init();

	// Create and find the angle of each triangle subdivision.
	float angle = 360 / a_nSubdivisions;
	float currentAngle = 0.0f;

	/* Create 4 vector3 vector list for the top and bottom outer
	 * and inner circles. */ 
	std::vector<vector3> innerCicleTopVertices;
	std::vector<vector3> innerCircleBottomVertices;
	std::vector<vector3> outerCircleTopVertices;
	std::vector<vector3> outerCircleBottomVertices;

	// Using a for loop of the subdivision.
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		/* Find the currnet angle that lies on the first and second 
		 * verticles. */
		float firstAngle = glm::radians(currentAngle);

		/* Find the second angle that lies on the third vertex. */
		float secondAngle = glm::radians(currentAngle + angle);

		/* Find the x, y and z coordinate of the 3 vertices in the 
		 * triangle of the inner top. */
		vector3 originTopPoint = vector3(0.0f, 0.0f, 0.0f);
		vector3 secondTopInnerVertex = vector3(
			glm::cos(firstAngle) * a_fInnerRadius,
			glm::sin(firstAngle) * a_fInnerRadius,
			0.0f);
		vector3 thirdTopInnerVertex = vector3(
			glm::cos(secondAngle) * a_fInnerRadius,
			glm::sin(secondAngle) * a_fInnerRadius,
			0.0f);

		/* Push the vertices to the inner circle top vertices vector
		 * list. */
		innerCicleTopVertices.push_back(originTopPoint);
		innerCicleTopVertices.push_back(secondTopInnerVertex);
		innerCicleTopVertices.push_back(thirdTopInnerVertex);

		/* Find the x, y, and z of the outer top circle vertices. */
		originTopPoint = vector3(0.0f, 0.0f, 0.0f);
		vector3 secondTopOuterVertex = vector3(
			glm::cos(firstAngle) * a_fOuterRadius,
			glm::sin(firstAngle) * a_fOuterRadius,
			0.0f);
		vector3 thirdTopOuterVertex = vector3(
			glm::cos(secondAngle) * a_fOuterRadius,
			glm::sin(secondAngle) * a_fOuterRadius,
			0.0f);

		// Push the vertices in the outerCircleTopVertex vector list.
		outerCircleTopVertices.push_back(originTopPoint);
		outerCircleTopVertices.push_back(secondTopOuterVertex);
		outerCircleTopVertices.push_back(thirdTopOuterVertex);

		// Increase the current angle by the angle.
		currentAngle += angle;
	}

	/* Use a for loop to increase the z or height of all the top outer
	 * and inner vertices of the circles. */
	for (uint loop = 0; loop < outerCircleTopVertices.size(); loop++)
	{
		/* Add height to each of the top outer circle vertices and push
		 * to the outer cirlce bottom vector list. */
		outerCircleBottomVertices.push_back(
			outerCircleTopVertices[loop] + 
			vector3(0.0f, 0.0f, a_fHeight));

		/* Add height to each of the top circer inner vertices and push
		 * it to the inner circle bottom vector list. */
		innerCircleBottomVertices.push_back(
			innerCicleTopVertices[loop] +
			vector3(0.0f, 0.0f, a_fHeight));
	}

	// Create a starting vertex.
	uint startingVertex = 1;

	// Draw the inner and outer quads of the cylinder.
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		// Using the top and bottow inner circle vertices and AddQuad().
		AddQuad(
			innerCircleBottomVertices[startingVertex],
			innerCircleBottomVertices[startingVertex + 1],
			innerCicleTopVertices[startingVertex],
			innerCicleTopVertices[startingVertex + 1]);

		AddQuad(
			outerCircleBottomVertices[startingVertex + 1],
			outerCircleBottomVertices[startingVertex],
			outerCircleTopVertices[startingVertex + 1],
			outerCircleTopVertices[startingVertex]);

		// Increase the starting vertex by 3.
		startingVertex += 3;
	}

	// Reset the starting vertex.
	startingVertex = 1;

	/* Create quads for the space between the top and bottom outer and
	 * inner vertices. */
	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	{
		// Using AddQuad() for all the top vertices.
		AddQuad(
			outerCircleTopVertices[startingVertex + 1],
			outerCircleTopVertices[startingVertex],
			innerCicleTopVertices[startingVertex + 1],
			innerCicleTopVertices[startingVertex]);

		// Using AddQuad for all the bottom circle vertices.
		AddQuad(
			outerCircleBottomVertices[startingVertex],
			outerCircleBottomVertices[startingVertex + 1],
			innerCircleBottomVertices[startingVertex],
			innerCircleBottomVertices[startingVertex + 1]);

		// Increase the starting vertex.
		startingVertex += 3;
	}

	// -------------------------------

	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}
void Mesh::GenerateTorus(float a_fOuterRadius, float a_fInnerRadius, int a_nSubdivisionsA, int a_nSubdivisionsB, vector3 a_v3Color)
{
	if (a_fOuterRadius < 0.01f)
		a_fOuterRadius = 0.01f;

	if (a_fInnerRadius < 0.005f)
		a_fInnerRadius = 0.005f;

	if (a_fInnerRadius > a_fOuterRadius)
		std::swap(a_fInnerRadius, a_fOuterRadius);

	if (a_nSubdivisionsA < 3)
		a_nSubdivisionsA = 3;
	if (a_nSubdivisionsA > 360)
		a_nSubdivisionsA = 360;

	if (a_nSubdivisionsB < 3)
		a_nSubdivisionsB = 3;
	if (a_nSubdivisionsB > 360)
		a_nSubdivisionsB = 360;

	Release();
	Init();
	
	// Create the angle for one circle creation.
	float angle = static_cast<float>(2 * PI) / static_cast<float>(a_nSubdivisionsA);

	// Create a list that holds a list of each new translated and rotated points.
	std::vector<std::vector<vector3>> collectionOfCircles;

	// Create a list that holds the initial created circle vertices.
	std::vector<vector3> circleVertices;

	// Create a list for each new translated and rotated circle vertices.
	std::vector<vector3> newCircle;

	// Find the radius of the created circle.
	// By subtracting the outer radius by the inner radius and dividing by 2.
	float torusRadius = (a_fOuterRadius - a_fInnerRadius) / 2;

	// Using a for loop find the points for the first circle.
	for (uint i = 0; i < a_nSubdivisionsA; i++)
	{
		// Create a new vector using the current angle by finding the x, y and z.
		vector3 newVector = vector3(
			glm::cos(angle * i) * torusRadius,
			glm::sin(angle * i) * torusRadius,
			0.0f);

		// Push the vector to the circle vertices list.
		circleVertices.push_back(newVector);
	}

	// Create a list for the transformed origin of each transformed circle.
	std::vector<vector3> rotatedOriginVertices;

	/* Create a for loop that translate and rotate the create circle by:
	 * Using the subdivision, radius, angle and matrix 4.
	 * Using the inner radius plus the torus radius. */
	for (uint i = 0; i < a_nSubdivisionsA; i++)
	{
		// Create a matrix that rotate on the y axis using the current angle.
		matrix4 mat4Rotation = glm::rotate(IDENTITY_M4, angle * i, AXIS_Y);

		// Create a translated mat4 that move the vertex point in the x direction.
		// X direction = inner radius plus the torus radius.
		matrix4 mat4Translation = glm::translate(
			IDENTITY_M4,
			vector3(a_fInnerRadius + torusRadius, 0.0f, 0.0f));

		// Get a matrix that rotate on it y axis before translating its x axis
		matrix4 m4transform = mat4Rotation * mat4Translation;

		// Get the rotated origins for Debug Codes.
		vector3 rotatedOriginVertex = m4transform * vector4(vector3(), 1.0f);
		rotatedOriginVertices.push_back(rotatedOriginVertex);

		// For each new rotation create a circle with vertices that are tranformed
		// Based on the angle.
		for (uint j = 0; j < a_nSubdivisionsA; j++)
		{
			// Create a new vertex using the circle vertices and the transformed
			// matrix 4.
			vector3 newVertex = m4transform * vector4(circleVertices[j], 1.0f);
			
			// Push to the new circle using the first circle.
			newCircle.push_back(newVertex);
		}

		// Push the new circle to the collection of circles .
		collectionOfCircles.push_back(newCircle);

		// Clear the new circle.
		newCircle.clear();
	}

	// Create a nested loop that draws a quad using vertices of the created circle.
	// The first for loop is for the current circle you are on.
	for (uint i = 0; i < a_nSubdivisionsA; i++)
	{
		// Get the current and next circle.
		std::vector<vector3> firstCircle = collectionOfCircles[i];

		// Gives me error with only i + j but i fixed it with modulus.
		// This makes it circle back to 0.
		std::vector<vector3> secondCircle = collectionOfCircles[(i + 1) % a_nSubdivisionsA];

		// Using a for loop:
		for (uint j = 0; j < a_nSubdivisionsA; j++)
		{
			// Get the first Vertex of the first circle.
			vector3 firstVertex = firstCircle[j];

			// Get the first vertex of the second circle.
			vector3 secondVertex = secondCircle[j];

			// Get the next vertex of the first circle.
			vector3 thirdVertex = firstCircle[(j + 1) % a_nSubdivisionsA];

			// Get the next vertex of the second circle.
			vector3 fourthVertex = secondCircle[(j + 1) % a_nSubdivisionsA];

			// Use add quad to draw a quad faces.
			AddQuad(
				firstVertex,
				secondVertex,
				thirdVertex,
				fourthVertex);
		}
	}

#pragma region Debug Codes:

	//// Debug or Checker:
	//// Draw the circle using to check the first created circle.
	//for (uint i = 0; i < a_nSubdivisionsA; i++)
	//{
	//	AddTri(
	//		vector3(),
	//		circleVertices[i],
	//		circleVertices[(i + 1) % a_nSubdivisionsA]
	//	);
	//}

	//// Debug or Checker:
	//// Draw the each circle using their tranformed origin to check 
	//// the transformed created circles.
	//for (uint i = 0; i < a_nSubdivisionsA; i++)
	//{
	//	for (uint j = 0; j < a_nSubdivisionsA; j++)
	//	{
	//		AddTri(
	//			rotatedOriginVertices[i],
	//			collectionOfCircles[i][j],
	//			collectionOfCircles[i][(j + 1) % a_nSubdivisionsA]
	//		);

	//		AddTri(
	//			rotatedOriginVertices[i],
	//			collectionOfCircles[i][(j + 1) % a_nSubdivisionsA],
	//			collectionOfCircles[i][j]
	//		);
	//	}
	//}

	// Draw torus quad:
	// Get the loop for quads between the first and second circle.
	// Testing does not work:
	// Single number index make it too complex to understand like the
	// sphere. So,
	// I will instead try taking the first and second circle for the list
	// and get thier 1 and 2 vertex.
	//uint vertex1 = i;				// First circle current point
	//uint vertex2 = i + j;			// Second circle currnt point
	//uint vertex3 = i + 1 + (1);		// First circle -> next point
	//uint vertex4 = (i + 1) (j + (1));		// Second circle -> next point


	//collectionOfCircles[0][2];	collectionOfCircles[1][2];
	//collectionOfCircles[0][1];  collectionOfCircles[1][1];

	//collectionOfCircles[0][1];	collectionOfCircles[1][1];
	//collectionOfCircles[0][0];  collectionOfCircles[1][0];

	////---------------------------------------------------

	//collectionOfCircles[i][2];	collectionOfCircles[i + j][2];
	//collectionOfCircles[i][i + 1];  collectionOfCircles[i + j][1];

	//collectionOfCircles[i][1];	collectionOfCircles[i + j][1];
	//collectionOfCircles[i][0];  collectionOfCircles[i + j][0];

#pragma endregion


	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}
void Mesh::GenerateSphere(float a_fRadius, int a_nSubdivisions, vector3 a_v3Color)
{
	if (a_fRadius < 0.01f)
		a_fRadius = 0.01f;

	//Sets minimum and maximum of subdivisions
	if (a_nSubdivisions < 1)
	{
		GenerateCube(a_fRadius * 2.0f, a_v3Color);
		return;
	}
	if (a_nSubdivisions > 20)
		a_nSubdivisions = 20;

	Release();
	Init();

	/* With my first practical exam failure:
	 * I realised that how I draw my circle does not fit the RTSG 309 drawing procedure.
	 * I made drawing the circle more intricate and complex than it seemed.
	 * And with Professor Alberto explanation on how a circle should be simply drawn,
	 * I will now change my approach on how I draw the circle. */

	/* I believe the pivot point is properly centered at the origin as it start from the 
	 * center out and around the origin point now. Thank you. */

	// Final Trial #4:
	// Create a list that hold a list of points on the egde of a full circle.
	// Create a list that hold that hold different groups of vector3 vertices.
	std::vector<vector3> circleEgdeVertices;
	std::vector<std::vector<vector3>> listOfConcentricCircles;

	// Calculate the x, y and z for the sphere vertices using the equation.
	// Now use <= for additional bottom vertices to be created.
	for (uint firstLoop = 0; firstLoop <= a_nSubdivisions; firstLoop++)
	{
		// Get the current phi (vertical angle of the vertex).
		// float currentPhi = phi * firstLoop;
		float phi = static_cast<float>(PI) * firstLoop / static_cast<float>(a_nSubdivisions);

		/* Create a loop to find the vertices for the increasing horizontal
		 * angle on the same vertical angle. */
		for (uint secondLoop = 0; secondLoop < a_nSubdivisions; secondLoop++)
		{
			// Get the current theta (horizontal angle of the vertex).
			float theta = static_cast<float>(2 * PI) * secondLoop / 
				static_cast<float>(a_nSubdivisions);

			vector3 vertexOnCircleEdge = vector3(
				glm::sin(phi) * glm::cos(theta) * a_fRadius,
				glm::sin(phi) * glm::sin(theta) * a_fRadius,
				glm::cos(phi) * a_fRadius
			);

			// Push to the list of circle egde vertices.
			circleEgdeVertices.push_back(vertexOnCircleEdge);
		}
	}

	/* Took me a while(over 16 hours!) I did many retries as I kept missing the
	 * bottom path and others but I figured it out.*/
	// Draw each triangle.
	for (uint i = 0; i < a_nSubdivisions; i++)
	{
		// For the each horizontal points in the same phi angle vertical height.
		for (uint j = 0; j < a_nSubdivisions; j++)
		{
			// Get the current vertex and its adjacent vertices
			vector3 vertex1 = circleEgdeVertices[i * a_nSubdivisions + j];
			vector3 vertex2 = circleEgdeVertices[i * a_nSubdivisions + (j + 1) % a_nSubdivisions];
			vector3 vertex3 = circleEgdeVertices[(i + 1) * a_nSubdivisions + j];
			vector3 vertex4 = circleEgdeVertices[(i + 1) * a_nSubdivisions + (j + 1) % a_nSubdivisions];

			// Add each bottom and top individual triangles for the full face quad.
			AddTri(vertex3, vertex4, vertex2);
			AddTri(vertex3, vertex2, vertex1);
		}

		// Debug test.
		uint debugTest = 0;
	}

#pragma region Circle Trials Memory:
	// Trial #3.
// ---------------------------------------------------------------------
// // Find the angle in radians of each point on the edge of the circle.
// 2 * PI(3.15 radians) {(360 in degrees)} / number of triangles or divisions drawn.
//float theta = static_cast<float>(2 * PI) / static_cast<float>(a_nSubdivisions);
//float phi = static_cast<float>(PI) / static_cast<float>(a_nSubdivisions);

// Create a list that hold a list of points on the egde of a full circle.
// Create a list that hold that hold different groups of vector3 vertices.
//std::vector<vector3> circleEgdeVertices;
//std::vector<std::vector<vector3>> listOfConcentricCircles;

//// Calculate the x, y and z for the sphere vertices using the equation.
//for (uint i = 0; i < a_nSubdivisions; i++)
//{
//	// Get the current theta.
//	float currentTheta = theta * i;

//	// Find the vertices on the sphere edge.
//	vector3 vertexOnCircleEdge = vector3(
//		glm::cos(currentTheta) * a_fRadius,
//		glm::sin(currentTheta) * a_fRadius,
//		0.0f
//	);

//	// Push to the list of circle egde vertices.
//	circleEgdeVertices.push_back(vertexOnCircleEdge);
//}
//// Create an origin point or vertex of the circle.
//vector3 originVertex = vector3();

//// Draw out the circle using triangles.
//for (uint i = 0; i < a_nSubdivisions; i++)
//{
//	AddTri(
//		originVertex,
//		circleEgdeVertices[i],
//		circleEgdeVertices[(i + 1) % a_nSubdivisions]
//	);
//}

//for (uint i = 0; i < a_nSubdivisions - 1; i++)
//{
//	for (uint j = 0; j < a_nSubdivisions; j++)
//	{
//		// Get the current vertex and its adjacent vertices
//		vector3 vertex1 = circleEgdeVertices[i * a_nSubdivisions + j];
//		vector3 vertex2 = circleEgdeVertices[i * a_nSubdivisions + (j + 1) % a_nSubdivisions];
//		vector3 vertex3 = circleEgdeVertices[(i + 1) * a_nSubdivisions + j];
//		vector3 vertex4 = circleEgdeVertices[(i + 1) * a_nSubdivisions + (j + 1) % a_nSubdivisions];

//		//AddTri(vertex3, vertex4, vertex2); 
//		//AddTri(vertex3, vertex2, vertex1);

//		AddTri(vertex3, vertex4, vertex2);
//		AddTri(vertex3, vertex2, vertex1);
//	}
//}


/*for (uint i = 0; i < a_nSubdivisions; i++)
{
	for (uint j = 0; j < a_nSubdivisions; j++)
	{

	}
}*/



// Scaled out multilayered circle connected with faces : Trial #2
// ---------------------------------------------------------------------------------------
//// Create an angle and current angle.
//float angle = 360 / a_nSubdivisions;
//float currentAngle = 0.0f;

//// Create a first and second angle that can be accessed globally in scope.
//float firstAngle;
//float secondAngle;

//// Create a vector list that store each circle vertice in its own loop.
//std::vector<std::vector<vector3>> listOfRotatedCircles;

//// Create a list that holds all the vertices of one circle.
//std::vector<vector3> newCircle;

//// First create a one cirle using the number of divisions and angle.
//for (uint loop = 0; loop < a_nSubdivisions; loop++)
//{
//	// Calculate the first and second angle for all three vertices.
//	firstAngle = glm::radians(currentAngle);
//	secondAngle = glm::radians(currentAngle + angle);

//	/* Calculate the first, second and third vertices using the first
//	 * and second angle. */
//	vector3 originVertex = vector3();

//	vector3 secondVertex = vector3(
//		glm::cos(firstAngle) * a_fRadius,
//		glm::sin(firstAngle) * a_fRadius,
//		0.0f);

//	vector3 thirdVertex = vector3(
//		glm::cos(secondAngle) * a_fRadius,
//		glm::sin(secondAngle) * a_fRadius,
//		0.0f);

//	// Push all the vertices point to the newCircle list.
//	newCircle.push_back(originVertex);
//	newCircle.push_back(secondVertex);
//	newCircle.push_back(thirdVertex);

//	// Increase the current angle by the angle.
//	currentAngle += angle;
//}

//// Reset the current angle to 0.0f.
//currentAngle = 0.0f;

//// Push the first circle to the list of rotated circle.
//// listOfRotatedCircles.push_back(newCircle);

//std::vector<std::vector<vector3>> listOfCircles;
//std::vector<vector3> scaledCircle;

//// Push the new circle to the list.
//listOfCircles.push_back(newCircle);

//// Create another loop using the subdivisions.
//for (uint loop = 1; loop < 3; loop++)
//{
//	// Use a for loop that rotate each point in the new vertex over the y.
//	// Using the number of points in the new circle.
//	for (uint secondLoop = 0; secondLoop < newCircle.size(); secondLoop++)
//	{
//		// Create a matrix that is scale over the x, y and z axis.
//		// Using the angle.
//		matrix4 scaledMatrix4 = glm::scale
//		(IDENTITY_M4,
//			vector3(1.0f - loop * 0.2f, 1.0f - loop * 0.2f, 1.0f - loop * 0.2f));

//		// Create a scaled vector4 of the given point using:
//		// The scaled matrix and the coverted mat4 of the point.
//		vector4 scaledPoint = scaledMatrix4 * glm::vec4(newCircle[secondLoop], 1.0f);

//		// Convert the vector4 point back to vector3 and set to the newPoint.
//		// newCircle[secondLoop] = glm::vec3(rotatedPoint);

//		// Increase the z height by 0.3 and loop.
//		scaledCircle.push_back(glm::vec3(scaledPoint) + vector3(0.0f, 0.0f, 0.3f * loop));
//	}

//	// Add the newCircle to the list of rotated circle.
//	listOfCircles.push_back(scaledCircle);

//	// Clear the current circle.
//	scaledCircle.clear();
//}

//// Create a new list fouth circle.
//std::vector<vector3> nextCircle;

//// Add a circle that is - 0.2 * 2 plus z height or circle 2 + z height.
//for (uint loop = 0; loop < listOfCircles[1].size(); loop++)
//{
//	// Push the added circle vertices to the next circle.
//	nextCircle.push_back(listOfCircles[1][loop] + vector3(0.0f, 0.0f, -0.3f * 2));
//}

//// Add next circle to list of circles.
//listOfCircles.push_back(nextCircle);

//// Clear the next circle and redo for new circle.
//nextCircle.clear();

//// Add - 0.3 * 4 of z height to each point of the newCircle.
//for (uint loop = 0; loop < listOfCircles[2].size(); loop++)
//{
//	nextCircle.push_back(listOfCircles[2][loop] + vector3(0.0f, 0.0f, -0.3f * 4));
//}

//// Add the next circle to the list of circle.
//listOfCircles.push_back(nextCircle);

//// Clear the next circle.
//nextCircle.clear();

//// For each of the origin points in the first cirlce increase them by 0.2f.
//for (uint firstLoop = 0; firstLoop < listOfCircles[4].size(); firstLoop++)
//{
//	if (firstLoop % 3 == 0)
//	{
//		nextCircle.push_back(listOfCircles[4][firstLoop] + vector3(0.0f, 0.0f, -0.2f));
//	}
//	else
//	{
//		nextCircle.push_back(listOfCircles[4][firstLoop]);
//	}
//}

//// Set the first circle in the list to next circle.
//listOfCircles[4] = nextCircle;

//nextCircle.clear();

//// For each of the origin points in the first cirlce increase them by 0.2f.
//for (uint firstLoop = 0; firstLoop < listOfCircles[2].size(); firstLoop++)
//{
//	if (firstLoop % 3 == 0)
//	{
//		nextCircle.push_back(listOfCircles[2][firstLoop] + vector3(0.0f, 0.0f, 0.2f));
//	}
//	else
//	{
//		nextCircle.push_back(listOfCircles[2][firstLoop]);
//	}
//}

//// Set the first circle in the list to next circle.
//listOfCircles[2] = nextCircle;

//// Rearrage for a finalized version.
//std::vector<std::vector<vector3>> finalCircleVertices;

//finalCircleVertices.push_back(listOfCircles[2]);
//finalCircleVertices.push_back(listOfCircles[1]);
//finalCircleVertices.push_back(listOfCircles[3]);
//finalCircleVertices.push_back(listOfCircles[0]);
//finalCircleVertices.push_back(listOfCircles[4]);

//for (uint i = 0; i < finalCircleVertices.size(); i++)
//{
//	// Create a number thta keeps track of vertex to start drawing at.
//	uint startingVertex = 0;

//	// Use a for loop to draw the first circle for reference.
//	for (uint loop = 0; loop < a_nSubdivisions; loop++)
//	{
//		// Use add trig to draw divisions of the circle.
//		AddTri(
//			finalCircleVertices[i][startingVertex],
//			finalCircleVertices[i][startingVertex + 1],
//			finalCircleVertices[i][startingVertex + 2]);

//		// Increase the starting vertex index by 3.
//		startingVertex += 3;
//	}
//}

// First Code: Trial #1
// ---------------------------------------------------------------------------------
	// Draw the quads tommorow or on wednesday.

	//for (uint i = 0; i < listOfRotatedCircles.size(); i++)
	//{
	//	// Create a number that keeps track of vertex to start drawing at.
	//	uint startingVertex = 0;

	//	// Use a for loop to draw the first circle for reference.
	//	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	//	{
	//		// Use add trig to draw divisions of the circle.
	//		AddTri(
	//			listOfRotatedCircles[i][startingVertex],
	//			listOfRotatedCircles[i][startingVertex + 2],
	//			listOfRotatedCircles[i][startingVertex + 1]);

	//		// Increase the starting vertex index by 3.
	//		startingVertex += 3;
	//	}
	//}



	//// Create another loop using the subdivisions.
	//for (uint loop = 0; loop < a_nSubdivisions; loop++)
	//{
	//	// Use a for loop that rotate each point in the new vertex over the y.
	//	// Using the number of points in the new circle.
	//	for (uint secondLoop = 0; secondLoop < newCircle.size(); secondLoop++)
	//	{
	//		// Create a matrix that is rotated over the y axis.
	//		// Using the angle.
	//		matrix4 rotatedYMatrix4 = glm::rotate(
	//			IDENTITY_M4,
	//			glm::radians(currentAngle),
	//			vector3(0.0f, 1.0f, 0.0f));

	//		// Create a roatated vector4 of the given point using:
	//		// The rotated matrix and the coverted mat4 of the point.
	//		vector4 rotatedPoint = rotatedYMatrix4 * glm::vec4(newCircle[secondLoop], 1.0f);

	//		// Convert the vector4 point back to vector3 and set to the newPoint.
	//		// newCircle[secondLoop] = glm::vec3(rotatedPoint);

	//		rotatedCircle.push_back(rotatedPoint);
	//	}

	//	// Add the newCircle to the list of rotated circle.
	//	listOfRotatedCircles.push_back(rotatedCircle);

	//	rotatedCircle.clear();

	//	currentAngle += angle;
	//}


	//for (uint i = 0; i < listOfRotatedCircles.size(); i++)
	//{
	//	// Create a number thta keeps track of vertex to start drawing at.
	//	uint startingVertex = 0;

	//	// Use a for loop to draw the first circle for reference.
	//	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	//	{
	//		// Use add trig to draw divisions of the circle.
	//		AddTri(
	//			listOfRotatedCircles[i][startingVertex],
	//			listOfRotatedCircles[i][startingVertex + 1],
	//			listOfRotatedCircles[i][startingVertex + 2]);

	//		// Increase the starting vertex index by 3.
	//		startingVertex += 3;
	//	}
	//}

	//for (uint i = 0; i < listOfRotatedCircles.size(); i++)
	//{
	//	// Create a number thta keeps track of vertex to start drawing at.
	//	uint startingVertex = 0;

	//	// Use a for loop to draw the first circle for reference.
	//	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	//	{
	//		// Use add trig to draw divisions of the circle.
	//		AddTri(
	//			listOfRotatedCircles[i][startingVertex],
	//			listOfRotatedCircles[i][startingVertex + 2],
	//			listOfRotatedCircles[i][startingVertex + 1]);

	//		// Increase the starting vertex index by 3.
	//		startingVertex += 3;
	//	}
	//}

	//// Draw quad
	//for (uint i = 0; i < listOfRotatedCircles.size(); i++)
	//{
	//	// Create a number thta keeps track of vertex to start drawing at.
	//	uint startingVertex = 0;

	//	// Use a for loop to draw the first circle for reference.
	//	for (uint loop = 0; loop < a_nSubdivisions; loop++)
	//	{
	//		// Use add trig to draw divisions of the circle.
	//		AddQuad(
	//			listOfRotatedCircles[]
	//		);
	//	}
	//}

	// Use add trig to draw divisions of the circle.

// ------------------------------------------------

	/*AddQuad(
		listOfRotatedCircles[0][7],
		listOfRotatedCircles[1][7],
		listOfRotatedCircles[0][2],
		listOfRotatedCircles[1][2]
	);*/

	/*AddQuad(
		listOfRotatedCircles[1][7],
		listOfRotatedCircles[2][7],
		listOfRotatedCircles[1][2],
		listOfRotatedCircles[2][2]
	);*/

	//AddQuad(
	//	listOfRotatedCircles[2][7],
	//	listOfRotatedCircles[3][7],
	//	listOfRotatedCircles[2][2],
	//	listOfRotatedCircles[3][2]
	//);

	//AddQuad(
	//	listOfRotatedCircles[3][7],
	//	listOfRotatedCircles[4][7],
	//	listOfRotatedCircles[3][2],
	//	listOfRotatedCircles[4][2]
	//);

	//AddQuad(
	//	listOfRotatedCircles[3][7],
	//	listOfRotatedCircles[4][7],
	//	listOfRotatedCircles[3][2],
	//	listOfRotatedCircles[4][2]
	//);

	//AddQuad(
	//	listOfRotatedCircles[4][7],
	//	listOfRotatedCircles[0][7],
	//	listOfRotatedCircles[4][2],
	//	listOfRotatedCircles[0][2]
	//);

	////---------------------------------

	//AddTri(
	//	listOfRotatedCircles[0][2],
	//	listOfRotatedCircles[1][2],
	//	listOfRotatedCircles[0][1]
	//);

	//AddTri(
	//	listOfRotatedCircles[1][2],
	//	listOfRotatedCircles[2][2],
	//	listOfRotatedCircles[1][1]
	//);

	//AddTri(
	//	listOfRotatedCircles[2][2],
	//	listOfRotatedCircles[3][2],
	//	listOfRotatedCircles[2][1]
	//);

	//AddTri(
	//	listOfRotatedCircles[3][2],
	//	listOfRotatedCircles[4][2],
	//	listOfRotatedCircles[3][1]
	//);

	//AddTri(
	//	listOfRotatedCircles[4][2],
	//	listOfRotatedCircles[0][2],
	//	listOfRotatedCircles[4][1]
	//);

	////----------------------------
	//AddTri(
	//	listOfRotatedCircles[0][7],
	//	listOfRotatedCircles[0][11],
	//	listOfRotatedCircles[1][7]
	//);

	// -------------------------------
#pragma endregion


	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}

void Mesh::GenerateCircle(float a_fRadius, int a_nSubdivisions, vector3 a_v3Color)
{
	if (a_fRadius < 0.01f)
		a_fRadius = 0.01f;

	//Sets minimum and maximum of subdivisions
	if (a_nSubdivisions < 3)
	{
		return;
	}
	if (a_nSubdivisions > 20)
		a_nSubdivisions = 20;

	Release();
	Init();

	// Replace this with your code
	//Calculate an angle for each increment
	float fDelta = static_cast<float>(2.0f * PI) / static_cast<float>(a_nSubdivisions);
	//make a place to hold your new vertices
	std::vector<vector3> pointList;
	//Create new points around the circumference using cos(t), sin(t) as many as subdivisions
	for (uint i = 0; i < a_nSubdivisions; i++)
	{
		vector3 v3NewPoint(	glm::cos(fDelta * i) * a_fRadius,
							glm::sin(fDelta * i) * a_fRadius,
							0.0f);
		pointList.push_back(v3NewPoint);
	}
	vector3 v3Origin; // all triangles will share an origin
	//for each point use the next point and the origin, 
	//once you are out of points use the first again (%)
	for (uint i = 0; i < a_nSubdivisions; i++)
	{
		AddTri(v3Origin, pointList[i], pointList[(i + 1) % a_nSubdivisions]);
	}
	// -------------------------------

	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();

}
void Mesh::GenerateCCircles(float a_fRadius, int a_nSubdivisions, int a_nCircles, vector3 a_v3Color)
{
	if (a_fRadius < 0.01f)
		a_fRadius = 0.01f;

	//Sets minimum and maximum of subdivisions
	if (a_nSubdivisions < 3)
	{
		return;
	}
	if (a_nSubdivisions > 20)
		a_nSubdivisions = 20;

	Release();
	Init();

	// Replace this with your code
	//Calculate an angle for each increment
	float fDelta = static_cast<float>(2.0f * PI) / static_cast<float>(a_nSubdivisions);
	//make a place to hold your new vertices
	std::vector<vector3> pointList;
	//Create new points around the circumference using cos(t), sin(t) as many as subdivisions
	for (uint i = 0; i < a_nSubdivisions; i++)
	{
		vector3 v3NewPoint(glm::cos(fDelta * i) * a_fRadius,
			glm::sin(fDelta * i) * a_fRadius,
			0.0f);
		pointList.push_back(v3NewPoint);
	}

	vector3 v3Origin; // all triangles will share an origin
	//for each point use the next point and the origin, 
	//once you are out of points use the first again (%)
	for (uint i = 0; i < a_nSubdivisions; i++)
	{
		AddTri(v3Origin, pointList[i], pointList[(i + 1) % a_nSubdivisions]);
	}

	//create additional circles here
	float fTheta = static_cast<float>(2.0 * PI) / static_cast<float>(a_nCircles - 1);
	for (uint j = 0; j < a_nCircles - 1; j++)
	{
		// Make a backup of the original list of points point
		std::vector<vector3> newPointList = pointList;
		
		// Create the offset matrix to store the transform
		matrix4 m4Offset = glm::rotate(matrix4(), fTheta * j, vector3(0.0f, 1.0f, 0.0f));
		
		//apply the offset to each of the vertices that will make the other circles
		for (uint i = 0; i < a_nSubdivisions; i++)
		{
			newPointList[i] = m4Offset * vector4(newPointList[i], 1.0f);
		}
		
		//create the new circle
		for (uint i = 0; i < a_nSubdivisions; i++)
		{
			AddTri(v3Origin, newPointList[i], newPointList[(i + 1) % a_nSubdivisions]);
		}
	}
	// -------------------------------

	// Adding information about color
	CompleteMesh(a_v3Color);
	CompileOpenGL3X();
}