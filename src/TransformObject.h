#pragma once
#include "ofMain.h"

//  Kevin M. Smith - CS 134 SJSU
//

//  Base class for any object that needs a transform.
//
class TransformObject {
public:
	TransformObject();
	glm::vec3 position, scale;
	float	rotation;
	bool	bSelected;
	void setPosition(const glm ::vec3 &);

	glm::mat4 getTransform() {
		glm::mat4 T = glm::translate(glm::mat4(1.0), position);
		glm::mat4 R = glm::rotate(glm::mat4(1.0), glm::radians(rotation), glm::vec3(0, 0, -1));
		glm::mat4 S = glm::scale(glm::mat4(1.0), scale);
		return (T * R * S);
	}
};
