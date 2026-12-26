#pragma once

#include "SkillObjectClass.hh"

#include <string>

class SkillObjectSpear : public SkillObjectClass
{
public:
	SkillObjectSpear(int pos_x, int pos_y, int vx, int vy, int skill_level, time_t created_time);

	// Move instance as time goes by.
	virtual void FrameMove(time_t curr_time, time_t time_delta,
		const class FieldClass* ground) override final;

	// Should be called after processing any collision with monsters. 
	virtual bool Frame(time_t curr_time, time_t time_delta, class SoundClass* sound_manager) override final;

	// Render this instance to game scene.
	virtual void Draw(time_t curr_time, time_t time_delta, class ShaderManager* shader_manager,
		class GraphicResources* graphic_resources) const final;

	// Should be called when this instance is collided with any valid(live) monster.
	virtual bool OnCollided(class MonsterClass* monster, time_t collided_time);

	virtual XMMATRIX GetGlobalShapeTransform(time_t curr_time) const;

private:
	float angle_;
};

class SkillObjectBead : public SkillObjectClass
{
public:
	SkillObjectBead(int pos_x, int pos_y, int vx, int vy, int skill_level, time_t created_time);

	// Move instance as time goes by.
	virtual void FrameMove(time_t curr_time, time_t time_delta,
		const class FieldClass* ground) override final;

	// Should be called after processing any collision with monsters. 
	virtual bool Frame(time_t curr_time, time_t time_delta, class SoundClass* sound_manager) override final;

	// Render this instance to game scene.
	virtual void Draw(time_t curr_time, time_t time_delta, class ShaderManager* shader_manager,
		class GraphicResources* graphic_resources) const final;

	// Should be called when this instance is collided with any valid(live) monster.
	virtual bool OnCollided(class MonsterClass* monster, time_t collided_time);

	virtual XMMATRIX GetGlobalShapeTransform(time_t curr_time) const;
};

class SkillObjectLeg : public SkillObjectClass
{
public:
	SkillObjectLeg(int pos_x, int skill_level, time_t created_time);

	// Move instance as time goes by.
	virtual void FrameMove(time_t curr_time, time_t time_delta,
		const class FieldClass* ground) override final;

	// Should be called after processing any collision with monsters. 
	virtual bool Frame(time_t curr_time, time_t time_delta, class SoundClass* sound_manager) override final;

	// Render this instance to game scene.
	virtual void Draw(time_t curr_time, time_t time_delta, class ShaderManager* shader_manager,
		class GraphicResources* graphic_resources) const final;

	// Should be called when this instance is collided with any valid(live) monster.
	virtual bool OnCollided(class MonsterClass* monster, time_t collided_time);

	virtual XMMATRIX GetGlobalShapeTransform(time_t curr_time) const;
};

class SkillObjectBasic : public SkillObjectClass
{
public:
	SkillObjectBasic(int pos_x, int pos_y, int vx,
		int skill_level, time_t created_time);

	// Move instance as time goes by.
	virtual void FrameMove(time_t curr_time, time_t time_delta,
		const class FieldClass* ground) override final;

	// Should be called after processing any collision with monsters. 
	virtual bool Frame(time_t curr_time, time_t time_delta, class SoundClass* sound_manager) override final;

	// Render this instance to game scene.
	virtual void Draw(time_t curr_time, time_t time_delta, class ShaderManager* shader_manager,
		class GraphicResources* graphic_resources) const final;

	// Should be called when this instance is collided with any valid(live) monster.
	virtual bool OnCollided(class MonsterClass* monster, time_t collided_time);

	virtual XMMATRIX GetGlobalShapeTransform(time_t curr_time) const;
};

class SkillObjectShield : public SkillObjectClass
{
public:
	SkillObjectShield(int pos_x, int pos_y,
		int vx, int vy, int skill_level, time_t created_time);

	// Move instance as time goes by.
	virtual void FrameMove(time_t curr_time, time_t time_delta,
		const class FieldClass* ground) override final;

	// Should be called after processing any collision with monsters. 
	virtual bool Frame(time_t curr_time, time_t time_delta, class SoundClass* sound_manager) override final;

	// Render this instance to game scene.
	virtual void Draw(time_t curr_time, time_t time_delta, class ShaderManager* shader_manager,
		class GraphicResources* graphic_resources) const final;

	// Should be called when this instance is collided with any valid(live) monster.
	virtual bool OnCollided(class MonsterClass* monster, time_t collided_time);

	virtual XMMATRIX GetGlobalShapeTransform(time_t curr_time) const;
};

class SkillObjectGuardian : public SkillObjectClass
{
public:
	SkillObjectGuardian();

	// Move instance as time goes by.
	virtual void FrameMove(time_t curr_time, time_t time_delta,
		const class FieldClass* ground) override final {};

	// Should be called after processing any collision with monsters. 
	virtual bool Frame(time_t curr_time, time_t time_delta, class SoundClass* sound_manager) override final { return true;  };

	// Render this instance to game scene.
	virtual void Draw(time_t curr_time, time_t time_delta, class ShaderManager* shader_manager,
		class GraphicResources* graphic_resources) const final;

	// Should be called when this instance is collided with any valid(live) monster.
	virtual bool OnCollided(class MonsterClass* monster, time_t collided_time);

	virtual XMMATRIX GetGlobalShapeTransform(time_t curr_time) const;

	inline void SetPosition(int x, int y)
	{
		position_ = Vector2d(x, y);
	}
};