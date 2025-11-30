//
// Created by Yeo Shu Heng on 30/11/25.
//

#ifndef WEAK_POINTER_H
#define WEAK_POINTER_H

#include "control_box.h";
#include "shared_pointer.h";

/**
 * @class WeakPointer
 *
 * WeakPointer provides a way to reference an object managed by SharedPointer without
 * affecting its lifetime or taking ownership,
 * preventing circular references that could lead to memory leaks.
 *
 * @tparam T The type of the object being managed.
 */
template<typename T>
class WeakPointer {
    T *val_ptr = nullptr;
    IControlBox *cb_ptr = nullptr;

public:
    WeakPointer() = default;

    WeakPointer(const WeakPointer &other) {
        on_acquire(other);
    }

    WeakPointer(WeakPointer &&other) noexcept {
        val_ptr = other.val_ptr;
        cb_ptr = other.cb_ptr;
        other.val_ptr = nullptr;
        other.cb_ptr = nullptr;
    }

    ~WeakPointer() { on_release(); }

    WeakPointer &operator=(const WeakPointer &other) {
        if (this != &other) {
            on_release();
            on_acquire(other);
        }
        return *this;
    }

    WeakPointer &operator=(WeakPointer &&other) noexcept {
        if (this != &other) {
            on_release();
            val_ptr = other.val_ptr;
            cb_ptr = other.cb_ptr;
            other.val_ptr = nullptr;
            other.cb_ptr = nullptr;
        }
        return *this;
    }

    /**
     * Checks if underlying value is still valid and creates a StrongPointer to value if valid.
     *
     * @return A strong pointer to the reference, nullptr if the reference is no longer valid.
     */
    SharedPointer<T> lock() {
        if (is_expired()) return SharedPointer<T>();

        SharedPointer<T> sp;

        // we use the value pointer from control box.
        // if strong count is zero, weak pointer's value should be deleted, this prevents
        // dangling pointer problems.
        sp.val_ptr = static_cast<ControlBox<T> *>(cb_ptr)->v_ptr;
        sp.cb_ptr = cb_ptr;
        cb_ptr->n_strong++;

        return sp;
    }

    [[nodiscard]] size_t in_use() const { return cb_ptr ? cb_ptr->n_strong : 0; }

private:
    /**
     * Allows the current weak pointer to copy underlying value from another weak pointer.
     *
     * @param other The weak pointer to copy underlying value from.
     */
    void on_acquire(const WeakPointer &other) {
        val_ptr = other.val_ptr;
        cb_ptr = other.cb_ptr;

        if (cb_ptr) {
            cb_ptr->n_weak++;
        }
    }

    /**
     * Reduces the number of weak pointers tracked by control box
     */
    void on_release() {
        if (cb_ptr) {
            cb_ptr->n_weak--;
            if (cb_ptr->n_weak == 0 && cb_ptr->n_strong == 0) {
                delete cb_ptr;
                cb_ptr = nullptr;
            }
        }
        val_ptr = nullptr;
        cb_ptr = nullptr;
    }

    /**
     * Checks if underlying value is still valid since it is controlled by strong pointer counts.
     *
     * @return If current weak pointer is expired.
     */
    [[nodiscard]] bool is_expired() const {
        return !cb_ptr || cb_ptr->n_strong == 0;
    }
};

#endif //WEAK_POINTER_H
