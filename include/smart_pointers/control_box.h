//
// Created by Yeo Shu Heng on 30/11/25.
//

#ifndef CONTROL_BOX_H
#define CONTROL_BOX_H

#include <cstddef>

class IControlBox {
public:
	size_t n_strong{0};
	size_t n_weak{0};

	virtual ~IControlBox() = default;
};

/**
 * @class ControlBox
 *
 * This class represents a control box for managing reference counts strong / weak pointers
 *
 * @tparam T The type of the underlying variable wrapped by control box.
 */
template<typename T>
class ControlBox final : public IControlBox {
public:
	T *v_ptr = nullptr;

	explicit ControlBox(T *ptr) : v_ptr(ptr) {
		n_strong = 1;
		n_weak = 0;
	}
};

#endif //CONTROL_BOX_H
