#include "MeshBuilder.h"
#include "LoadOBJ.h"
#include "Material.h"
#include <GL\glew.h>
#include <vector>
#include <iostream>

/******************************************************************************/
/*!
\brief
Generate the vertices of a reference Axes; Use red for x-axis, green for y-axis, blue for z-axis
Then generate the VBO/IBO and store them in Mesh object

\param meshName - name of mesh
\param lengthX - x-axis should start at -lengthX / 2 and end at lengthX / 2
\param lengthY - y-axis should start at -lengthY / 2 and end at lengthY / 2
\param lengthZ - z-axis should start at -lengthZ / 2 and end at lengthZ / 2

\return Pointer to mesh storing VBO/IBO of reference axes
*/
/******************************************************************************/
Mesh* MeshBuilder::GenerateAxes(const std::string &meshName, float lengthX, float lengthY, float lengthZ)
{
	Vertex v;
	std::vector<Vertex> vertex_buffer_data;
	std::vector<GLuint> index_buffer_data;

	//x-axis
	v.pos = glm::vec3(-lengthX, 0, 0); v.color = glm::vec3(1, 0, 0); vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(lengthX, 0, 0); v.color = glm::vec3(1, 0, 0); vertex_buffer_data.push_back(v);
	//y-axis
	v.pos = glm::vec3(0, -lengthY, 0); v.color = glm::vec3(0, 1, 0); vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0, lengthY, 0); v.color = glm::vec3(0, 1, 0); vertex_buffer_data.push_back(v);
	//z-axis
	v.pos = glm::vec3(0, 0, -lengthZ); v.color = glm::vec3(0, 0, 1); vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0, 0, lengthZ); v.color = glm::vec3(0, 0, 1); vertex_buffer_data.push_back(v);

	index_buffer_data.push_back(0);
	index_buffer_data.push_back(1);
	index_buffer_data.push_back(2);
	index_buffer_data.push_back(3);
	index_buffer_data.push_back(4);
	index_buffer_data.push_back(5);

	Mesh *mesh = new Mesh(meshName);

	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() * sizeof(Vertex), &vertex_buffer_data[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_data.size() * sizeof(GLuint), &index_buffer_data[0], GL_STATIC_DRAW);

	mesh->indexSize = index_buffer_data.size();
	mesh->mode = Mesh::DRAW_LINES;

	return mesh;
}

/******************************************************************************/
/*!
\brief
Generate the vertices of a quad; Use random color for each vertex
Then generate the VBO/IBO and store them in Mesh object

\param meshName - name of mesh
\param lengthX - width of quad
\param lengthY - height of quad

\return Pointer to mesh storing VBO/IBO of quad
*/
/******************************************************************************/
Mesh* MeshBuilder::GenerateQuad(const std::string &meshName, glm::vec3 color, float length)
{
	Vertex v;
	std::vector<Vertex> vertex_buffer_data;
	std::vector<GLuint> index_buffer_data;

	// Add the vertices here
	v.pos = glm::vec3(0.5f * length, -0.5f * length, 0.f);	    v.textCoord = glm::vec2(1, 0);  vertex_buffer_data.push_back(v); //v3
	v.pos = glm::vec3(0.5f * length, 0.5f * length, 0.f);	    v.textCoord = glm::vec2(1, 1); vertex_buffer_data.push_back(v); //v0
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, 0.f);	    v.textCoord = glm::vec2(0, 1); vertex_buffer_data.push_back(v); //v1
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, 0.f);	    v.textCoord = glm::vec2(0, 0);  vertex_buffer_data.push_back(v); //v2

	//tri1
	index_buffer_data.push_back(0);
	index_buffer_data.push_back(1);
	index_buffer_data.push_back(2);
	//tri2
	index_buffer_data.push_back(0);
	index_buffer_data.push_back(2);
	index_buffer_data.push_back(3);

	// Create the new mesh
	Mesh* mesh = new Mesh(meshName);

	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() * sizeof(Vertex), &vertex_buffer_data[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_data.size() * sizeof(GLuint), &index_buffer_data[0], GL_STATIC_DRAW);

	mesh->indexSize = index_buffer_data.size();
	mesh->mode = Mesh::DRAW_TRIANGLES;

	return mesh;
}

Mesh* MeshBuilder::GenerateSphere(const std::string& meshName, glm::vec3 color, float radius, int numSlice, int numStack)
{
	Vertex v; // Vertex definition
	std::vector<Vertex> vertex_buffer_data; // Vertex Buffer Objects (VBOs)
	std::vector<GLuint> index_buffer_data; // Element Buffer Objects(EBOs)
	v.color = color;

	float degreePerStack = glm::pi<float>() / numStack;
	float degreePerSlice = glm::two_pi<float>() / numSlice;
	for (unsigned stack = 0; stack < numStack + 1; ++stack) //stack
	{
		float phi = -glm::half_pi<float>() + stack * degreePerStack;
		for (unsigned slice = 0; slice < numSlice + 1; ++slice) //slice
		{
			float theta = slice * degreePerSlice;
			v.pos = glm::vec3(radius * glm::cos(phi) * glm::cos(theta),
				radius * glm::sin(phi),
				radius * glm::cos(phi) * glm::sin(theta));
			v.normal = glm::vec3(glm::cos(phi) * glm::cos(theta), glm::sin(phi), glm::cos(phi) * glm::sin(theta)); // do ts before pushing
			vertex_buffer_data.push_back(v);
		}
	}

	for (unsigned stack = 0; stack < numStack; ++stack)
	{
		for (unsigned slice = 0; slice < numSlice + 1; ++slice)
		{
			unsigned start = stack * (numSlice + 1);
			index_buffer_data.push_back(start + slice);
			index_buffer_data.push_back(start + slice + numSlice + 1);
		}
	}

	//mesh->mode = Mesh::DRAW_TRAINGLES

	// Create the new mesh
	Mesh* mesh = new Mesh(meshName);
	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() * sizeof(Vertex), &vertex_buffer_data[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_data.size() * sizeof(GLuint), &index_buffer_data[0], GL_STATIC_DRAW);
	mesh->indexSize = index_buffer_data.size();
	mesh->mode = Mesh::DRAW_TRIANGLE_STRIP;
	return mesh;
}

Mesh* MeshBuilder::GenerateCube(const std::string& meshName, glm::vec3 color, float length) {
	Vertex v;
	std::vector<Vertex> vertex_buffer_data;
	std::vector<GLuint> index_buffer_data;
	v.color = color;

	v.pos = glm::vec3(0.5f * length, 0.5f * length, 0.5f * length);		v.normal = glm::vec3(0, 0, 1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, 0, 1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, 0, 1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, 0.5f * length, 0.5f * length);		v.normal = glm::vec3(0, 0, 1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, 0, 1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, 0, 1);	vertex_buffer_data.push_back(v);

	v.pos = glm::vec3(0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, 0.5f * length, 0.5f * length);		v.normal = glm::vec3(1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(1, 0, 0);	vertex_buffer_data.push_back(v);

	v.pos = glm::vec3(0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, 1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, 0.5f * length, 0.5f * length);		v.normal = glm::vec3(0, 1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, 1, 0);	vertex_buffer_data.push_back(v);

	v.pos = glm::vec3(-0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 0, -1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 0, -1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 0, -1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 0, -1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 0, -1);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, 0, -1);	vertex_buffer_data.push_back(v);

	v.pos = glm::vec3(-0.5f * length, 0.5f * length, 0.5f * length);	v.normal = glm::vec3(-1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, -0.5f * length);	v.normal = glm::vec3(-1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(-1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, 0.5f * length, 0.5f * length);	v.normal = glm::vec3(-1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(-1, 0, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(-1, 0, 0);	vertex_buffer_data.push_back(v);

	v.pos = glm::vec3(-0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, -1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, -1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, -1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, -0.5f * length);	v.normal = glm::vec3(0, -1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, -1, 0);	vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * length, -0.5f * length, 0.5f * length);	v.normal = glm::vec3(0, -1, 0);	vertex_buffer_data.push_back(v);
																									 
	for (unsigned i = 0; i <= 36; ++i)
	{
		index_buffer_data.push_back(i);
	}

	Mesh* mesh = new Mesh(meshName);
	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() * sizeof(Vertex), &vertex_buffer_data[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_data.size() * sizeof(GLuint), &index_buffer_data[0], GL_STATIC_DRAW);
	mesh->indexSize = index_buffer_data.size();
	mesh->mode = Mesh::DRAW_TRIANGLE_STRIP;
	return mesh;
}


Mesh* MeshBuilder::GenerateCuboid(const std::string& meshName, glm::vec3 color, float lengthX, float lengthY, float lengthZ) {
	Vertex v;
	std::vector<Vertex> vertex_buffer_data;
	std::vector<GLuint> index_buffer_data;
	v.color = color;

	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, 0, 1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, 0, 1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);	v.normal = glm::vec3(0, 0, 1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, 0, 1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, 0, 1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);	v.normal = glm::vec3(0, 0, 1);  vertex_buffer_data.push_back(v);
																		      
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);		v.normal = glm::vec3(1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);		v.normal = glm::vec3(1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(1, 0, 0);  vertex_buffer_data.push_back(v);
																		      
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);		v.normal = glm::vec3(0, -1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(0, -1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, -1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);		v.normal = glm::vec3(0, -1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, -1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, -1, 0);  vertex_buffer_data.push_back(v);
																		      
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(0, 0, -1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);		v.normal = glm::vec3(0, 0, -1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(0, 0, -1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(0, 0, -1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);  	v.normal = glm::vec3(0, 0, -1);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(0, 0, -1);  vertex_buffer_data.push_back(v);
																		      
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(-1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(-1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);  	v.normal = glm::vec3(-1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, 0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(-1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);	v.normal = glm::vec3(-1, 0, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);  	v.normal = glm::vec3(-1, 0, 0);  vertex_buffer_data.push_back(v);
																		      
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);  	v.normal = glm::vec3(0, 1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);	v.normal = glm::vec3(0, 1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, 1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, -0.5f * lengthZ);  	v.normal = glm::vec3(0, 1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(-0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);	v.normal = glm::vec3(0, 1, 0);  vertex_buffer_data.push_back(v);
	v.pos = glm::vec3(0.5f * lengthX, -0.5f * lengthY, 0.5f * lengthZ);		v.normal = glm::vec3(0, 1, 0);  vertex_buffer_data.push_back(v);
																		      
	for (unsigned i = 0; i <= 36; ++i)
	{
		index_buffer_data.push_back(i);
	}

	Mesh* mesh = new Mesh(meshName);
	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() * sizeof(Vertex), &vertex_buffer_data[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_data.size() * sizeof(GLuint), &index_buffer_data[0], GL_STATIC_DRAW);
	mesh->indexSize = index_buffer_data.size();
	mesh->mode = Mesh::DRAW_TRIANGLE_STRIP;
	return mesh;
}

Mesh* MeshBuilder::GenerateRing(const std::string& meshName, glm::vec3 color, unsigned numSlice, float outerR, float innerR)
{
	Vertex v;
	v.color = color;
	std::vector<Vertex> vertex_buffer_data;
	std::vector<GLuint> index_buffer_data;

	float degreePerSlice = 360.f / numSlice;
	for (unsigned slice = 0; slice < numSlice + 1; ++slice)
	{
		float theta = slice * degreePerSlice;
		v.pos = glm::vec3(outerR * cos(theta), 0, outerR * sin(theta));
		vertex_buffer_data.push_back(v);

		v.pos = glm::vec3(innerR * cos(theta), 0, innerR * sin(theta));
		vertex_buffer_data.push_back(v);
	}
	for (unsigned slice = 0; slice < numSlice + 1; ++slice)
	{
		index_buffer_data.push_back(2 * slice);
		index_buffer_data.push_back(2 * slice + 1);
	}

	Mesh* mesh = new Mesh(meshName);
	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() * sizeof(Vertex), &vertex_buffer_data[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_data.size() * sizeof(GLuint), &index_buffer_data[0], GL_STATIC_DRAW);
	mesh->indexSize = index_buffer_data.size();
	mesh->mode = Mesh::DRAW_TRIANGLE_STRIP;
	return mesh;
}

Mesh* MeshBuilder::GenerateOBJHTML(const std::string& meshName, const std::string& file_path, const std::string& mtl_path)
{
	//Read vertices, texcoords & normals from OBJ
	std::vector<glm::vec3> vertices;
	std::vector<glm::vec2> uvs;
	std::vector<glm::vec3> normals;
	std::vector<Material> materials;
	bool success = LoadOBJMTL(file_path.c_str(), mtl_path.c_str(), vertices, uvs, normals, materials);
	if (!success) {
		std::cout << "Failed to generate" << std::endl;
		return NULL;
	}
	//Index the vertices, texcoords & normals properly
	std::vector<Vertex> vertex_buffer_data;
	std::vector<GLuint> index_buffer_data;
	IndexVBO(vertices, uvs, normals, index_buffer_data, vertex_buffer_data);
	Mesh* mesh = new Mesh(meshName);
	for (Material& material : materials)
		mesh->materials.push_back(material);
	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() * sizeof(Vertex), &vertex_buffer_data[0], GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, index_buffer_data.size() * sizeof(GLuint), &index_buffer_data[0], GL_STATIC_DRAW);
	mesh->indexSize = index_buffer_data.size();
	mesh->mode = Mesh::DRAW_TRIANGLES;
	return mesh;
}

Mesh* MeshBuilder::GenerateText(const std::string& meshName, unsigned numRow, unsigned numCol) {
	Vertex v;
	std::vector<Vertex> vertex_buffer_data;
	std::vector<unsigned> index_buffer_data;
	float width = 1.f / numCol;
	float height = 1.f / numRow;
	unsigned offset = 0;
	for (unsigned row = 0; row < numRow; ++row)
	{
		for (unsigned col = 0; col < numCol; ++col)
		{
			v.pos = glm::vec3(0.5f, 0.5f, 0.f);
			v.normal = glm::vec3(0, 0, 1);
			v.textCoord = glm::vec2(width * (col + 1), height * (numRow - row));
			vertex_buffer_data.push_back(v);
			v.pos = glm::vec3(-0.5f, 0.5f, 0.f);
			v.normal = glm::vec3(0, 0, 1);
			v.textCoord = glm::vec2(width * (col + 0), height * (numRow - row));
			vertex_buffer_data.push_back(v);
			v.pos = glm::vec3(-0.5f, -0.5f, 0.f);
			v.normal = glm::vec3(0, 0, 1);
			v.textCoord = glm::vec2(width * (col + 0), height * (numRow - 1 - row));
			vertex_buffer_data.push_back(v);
			v.pos = glm::vec3(0.5f, -0.5f, 0.f);
			v.normal = glm::vec3(0, 0, 1);
			v.textCoord = glm::vec2(width * (col + 1), height * (numRow - 1 - row));
			vertex_buffer_data.push_back(v);
			index_buffer_data.push_back(0 + offset);
			index_buffer_data.push_back(1 + offset);
			index_buffer_data.push_back(2 + offset);
			index_buffer_data.push_back(0 + offset);
			index_buffer_data.push_back(2 + offset);
			index_buffer_data.push_back(3 + offset);
			offset += 4;
		}
	}
	Mesh* mesh = new Mesh(meshName);
	glBindBuffer(GL_ARRAY_BUFFER, mesh->vertexBuffer);
	glBufferData(GL_ARRAY_BUFFER, vertex_buffer_data.size() *
		sizeof(Vertex), &vertex_buffer_data[0],
		GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->indexBuffer);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER,
		index_buffer_data.size() * sizeof(GLuint),
		&index_buffer_data[0],
		GL_STATIC_DRAW);
	mesh->mode = Mesh::DRAW_TRIANGLES;
	mesh->indexSize = index_buffer_data.size();
	return mesh;
}