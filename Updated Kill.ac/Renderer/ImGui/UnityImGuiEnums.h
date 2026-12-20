#pragma once


enum class VertexAttribute : int32_t
{
	//
	// Summary:
	//     Vertex position.
	Position,
	//
	// Summary:
	//     Vertex normal.
	Normal,
	//
	// Summary:
	//     Vertex tangent.
	Tangent,
	//
	// Summary:
	//     Vertex color.
	Color,
	//
	// Summary:
	//     Primary texture coordinate (UV).
	TexCoord0,
	//
	// Summary:
	//     Additional texture coordinate.
	TexCoord1,
	//
	// Summary:
	//     Additional texture coordinate.
	TexCoord2,
	//
	// Summary:
	//     Additional texture coordinate.
	TexCoord3,
	//
	// Summary:
	//     Additional texture coordinate.
	TexCoord4,
	//
	// Summary:
	//     Additional texture coordinate.
	TexCoord5,
	//
	// Summary:
	//     Additional texture coordinate.
	TexCoord6,
	//
	// Summary:
	//     Additional texture coordinate.
	TexCoord7,
	//
	// Summary:
	//     Bone blend weights for skinned Meshes.
	BlendWeight,
	//
	// Summary:
	//     Bone indices for skinned Meshes.
	BlendIndices
};

//
// Summary:
//     Data type of a VertexAttribute.
enum class VertexAttributeFormat : int32_t
{
	//
	// Summary:
	//     32-bit float number.
	Float32,
	//
	// Summary:
	//     16-bit float number.
	Float16,
	//
	// Summary:
	//     8-bit unsigned normalized number.
	UNorm8,
	//
	// Summary:
	//     8-bit signed normalized number.
	SNorm8,
	//
	// Summary:
	//     16-bit unsigned normalized number.
	UNorm16,
	//
	// Summary:
	//     16-bit signed normalized number.
	SNorm16,
	//
	// Summary:
	//     8-bit unsigned integer.
	UInt8,
	//
	// Summary:
	//     8-bit signed integer.
	SInt8,
	//
	// Summary:
	//     16-bit unsigned integer.
	UInt16,
	//
	// Summary:
	//     16-bit signed integer.
	SInt16,
	//
	// Summary:
	//     32-bit unsigned integer.
	UInt32,
	//
	// Summary:
	//     32-bit signed integer.
	SInt32
};

struct VertexAttributeDescriptor// TypeDefIndex: 12035
{
	VertexAttribute attribute_k__BackingField; // 0x0
	VertexAttributeFormat format_k__BackingField; // 0x4
	int dimension_k__BackingField; // 0x8
	int stream_k__BackingField; // 0xC
};



enum class MeshUpdateFlags : int32_t
{
	//
	// Summary:
	//     Indicates that Unity should perform the default checks and validation when you
	//     update a Mesh's data.
	Default = 0x0,
	//
	// Summary:
	//     Indicates that Unity should not check index values when you use Mesh.SetIndexBufferData
	//     to modify a Mesh's data.
	DontValidateIndices = 0x1,
	//
	// Summary:
	//     Indicates that Unity should not reset skinned mesh bone bounds when you modify
	//     Mesh data using Mesh.SetVertexBufferData or Mesh.SetIndexBufferData.
	DontResetBoneBounds = 0x2,
	//
	// Summary:
	//     Indicates that Unity should not notify Renderer components about a possible Mesh
	//     bounds change, when you modify Mesh data.
	DontNotifyMeshUsers = 0x4,
	//
	// Summary:
	//     Indicates that Unity should not recalculate the bounds when you set Mesh data
	//     using Mesh.SetSubMesh.
	DontRecalculateBounds = 0x8
};

static constexpr MeshUpdateFlags NoMeshChecks =
(MeshUpdateFlags)((int32_t)MeshUpdateFlags::DontNotifyMeshUsers | (int32_t)MeshUpdateFlags::DontRecalculateBounds |
	(int32_t)MeshUpdateFlags::DontResetBoneBounds | (int32_t)MeshUpdateFlags::DontValidateIndices);


enum class FindObjectsInactive : int32_t
{
	//
	// Summary:
	//     Don't include inactive objects in the array of objects that the function returns.
	Exclude,
	//
	// Summary:
	//     Include inactive objects in the array of objects that the function returns.
	Include
};

// Summary:
//     Options to specify if and how to sort objects returned by a function.
enum class FindObjectsSortMode : int32_t
{
	//
	// Summary:
	//     Don't sort the objects.
	None,
	//
	// Summary:
	//     Sort the objects by InstanceID in ascending order.
	InstanceID
};

enum class IndexFormat : int32_t
{
	UInt16,
	UInt32
};

enum class MeshTopology : int32_t
{
	//
	// Summary:
	//     Mesh is made from triangles.
	Triangles = 0,
	//
	// Summary:
	//     Mesh is made from quads.
	Quads = 2,
	//
	// Summary:
	//     Mesh is made from lines.
	Lines = 3,
	//
	// Summary:
	//     Mesh is a line strip.
	LineStrip = 4,
	//
	// Summary:
	//     Mesh is made from points.
	Points = 5
};

struct Boundss {
	Vector3 center; // or whatever members it has
	Vector3 size;

	Boundss(Vector3 c, Vector3 s) : center(c), size(s) {}
};

struct CSubMeshDescriptor
{
	Boundss       bounds;
	MeshTopology topology;
	int32_t      indexStart;
	int32_t      indexCount;
	int32_t      baseVertex;
	int32_t      firstVertex;
	int32_t      vertexCount;
};
