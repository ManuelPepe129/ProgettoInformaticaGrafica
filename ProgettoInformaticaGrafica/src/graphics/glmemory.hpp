#ifndef GLMEMORY_HPP
#define GLMEMORY_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <map>
#include <string>

/*
	class for buffer objects
	- VBOs, EBOs, etc
*/
class BufferObject {
public:
	// value/location
	GLuint val;
	// type of buffer (GL_ARRAY_BUFFER || GL_ELEMENT_ARRAY_BUFFER, etc)
	GLenum type;

	/*
		constructor
	*/

	// default and initialize with type
	BufferObject(GLenum type = GL_ARRAY_BUFFER)
		: type(type) {}

	// generate object
	void generate() {
		glGenBuffers(1, &val);
	}

	// bind object
	void bind() {
		glBindBuffer(type, val);
	}

	// set data (glBufferData)
	template<typename T>
	void setData(GLuint noElements, T* data, GLenum usage) {
		glBufferData(type, noElements * sizeof(T), data, usage);
	}

	// update data (glBufferSubData)
	template<typename T>
	void updateData(GLintptr offset, GLuint noElements, T* data) {
		glBufferSubData(type, offset, noElements * sizeof(T), data);
	}

	// set attribute pointers
	template<typename T>
	void setAttPointer(GLuint idx, GLint size, GLenum type, GLuint stride, GLuint offset, GLuint divisor = 0) {
		glVertexAttribPointer(idx, size, type, GL_FALSE, stride * sizeof(T), (void*)(offset * sizeof(T)));
		glEnableVertexAttribArray(idx);
		if (divisor > 0) {
			// reset _idx_ attribute every _divisor_ iteration (instancing)
			glVertexAttribDivisor(idx, divisor);
		}
	}

	// clear buffer objects (bind 0)
	void clear() {
		glBindBuffer(type, 0);
	}

	// cleanup
	void cleanup() {
		glDeleteBuffers(1, &val);
	}
};

/*
	class for array objects
	- VAO
*/
class ArrayObject {
public:
	// value/location
	GLuint val;

	// map of names to buffers (keyed by text: identical literals may have different addresses)
	std::map<std::string, BufferObject> buffers;

	// get buffer (override [])
	BufferObject& operator[](const char* key) {
		return buffers[key];
	}

	// generate object
	void generate() {
		glGenVertexArrays(1, &val);
	}

	// bind
	void bind() const {
		glBindVertexArray(val);
	}

	// draw arrays
	static void draw(const GLenum mode, const GLuint first, const GLuint count) {
		glDrawArrays(mode, static_cast<GLint>(first), static_cast<GLint>(count));
	}

	// draw
	// indices = byte offset into the bound EBO (pointer-sized, as OpenGL expects)
	static void draw(const GLenum mode, const GLuint count, const GLenum type, const GLintptr indices, const GLuint instanceCount = 1) {
		glDrawElementsInstanced(mode, static_cast<GLsizei>(count), type, reinterpret_cast<const void*>(indices), static_cast<GLsizei>(instanceCount));
	}

	// cleanup
	void cleanup() {
		glDeleteVertexArrays(1, &val);
		for (auto& pair : buffers) {
			pair.second.cleanup();
		}
	}

	// clear array object (bind 0)
	static void clear() {
		glBindVertexArray(0);
	}
};

#endif