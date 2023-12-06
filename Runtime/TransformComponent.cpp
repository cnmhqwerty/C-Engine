#include "stdafx.h"
#include "ComponentLibrary.h"

namespace Runtime
{
	void TransformComponent::Update() 
	{
		// update the absolute transform from the parent's transform
		GameObject* pParent;
		if ((pParent = owner->GetParent()) == nullptr)
		{
			m_xAbs = m_xPos; m_yAbs = m_yPos; m_rotAbs = m_rotation; m_xScaleAbs = m_xScale; m_yScaleAbs = m_yScale;
		}
		else
		{
			// get the parent's transform
			Runtime::TransformComponent* tr = pParent->GetComponent<Runtime::TransformComponent>();
			float c, s;
			c = cos(tr->m_rotAbs * 3.1415926f / 180.0f) * tr->m_xScaleAbs;
			s = sin(tr->m_rotAbs * 3.1415926f / 180.0f) * tr->m_yScaleAbs; // HL - not sure about this scale calc, revisit
			m_xAbs = tr->m_xAbs + m_xPos * c + m_yPos * s;
			m_yAbs = tr->m_yAbs - m_xPos * s + m_yPos * c;
			m_rotAbs = tr->m_rotation + m_rotation;
			m_xScaleAbs = m_xScale * tr->m_xScaleAbs;
			m_yScaleAbs = m_yScale * tr->m_yScaleAbs;
		}
	}
}