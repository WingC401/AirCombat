// ============================================================
// Component.h
// COMPONENT ÉNÉâÉXÇÃêÈåæ
// êßçÏé“ÅFChan WingChung
// ============================================================

#pragma once

class COMPONENT
{
protected:
	class GAME_OBJECT* m_pOwnerObject = nullptr;

public:
	COMPONENT() {}
	COMPONENT(GAME_OBJECT* pObject) { m_pOwnerObject = pObject; }
	virtual ~COMPONENT() {}

	virtual void Initialize() {};
	virtual void Finalize()   {};
	virtual void Update()     {};
	virtual void Draw()       {};
};