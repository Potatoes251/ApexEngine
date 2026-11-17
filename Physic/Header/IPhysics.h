#ifndef IPHYSICS
#define IPHYSICS


#include "LibMath/Vector/Vector3.h"


#include <vector>
#include <unordered_map>


namespace Apex::Physic
{
	inline LibMath::Vector3 GRAVITY = { 0.f, -9.81f, 0.f };

	class Collider;
	class RigidBodyComponent;
	struct Force;

	struct HitResult
	{
		size_t				m_objId;
		size_t				m_colliderId;
		size_t				m_bodyId;
		LibMath::Vector3	m_position;
		LibMath::Vector3	m_normal;
		float				m_distance;
	};

	class IPhysics
	{
	public:
		virtual ~IPhysics() = default;

		virtual void	CreateActor(Collider const& collider, RigidBodyComponent& rigidBody) = 0;
		virtual void	RemoveActor(RigidBodyComponent const& rigidbody) = 0;

		virtual bool	Raycast(HitResult& hit_out, LibMath::Vector3 position, LibMath::Vector3 direction, float distance, bool onlyStatic = false) = 0;
		virtual bool	Raycast(std::vector<HitResult>& hit_out, LibMath::Vector3 position, LibMath::Vector3 direction, float distance) = 0;
		virtual bool	Sweep(HitResult& hit_out, LibMath::Vector3 position, LibMath::Vector3 direction, Collider const& collider, float distance) = 0;
		virtual bool	Sweep(std::vector<HitResult>& hit_out, LibMath::Vector3 position, LibMath::Vector3 direction, Collider const& collider, float distance) = 0;

		// should be called inside a fixed update
		virtual void	Update(float deltaTime_s) = 0;
		
		virtual void	DrawColliders() = 0;
		virtual void	EditorSync() = 0;
	};

	// Factory
	IPhysics* CreatePhysXPhysic();
}

#endif // !IPHYSICS