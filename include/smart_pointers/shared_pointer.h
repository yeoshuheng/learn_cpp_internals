//
// Created by Yeo Shu Heng on 30/11/25.
//

#ifndef SHARED_POINTER_H
#define SHARED_POINTER_H

#include <utility>

#include "control_box.h";

/**
 * @class SharedPointer
 *
 * SharedPointer manages a dynamically allocated object through reference counting.
 * Multiple SharedPointer instances can share ownership of the same object, and
 * the object is deleted automatically when the last strong reference is destroyed.
 *
 * @tparam T The type of the object being managed.
 */
template<typename T>
class SharedPointer {
    T *val_ptr = nullptr;
    IControlBox *cb_ptr = nullptr;

public:
    SharedPointer() = default;

    explicit SharedPointer(T *val_ptr) : val_ptr(val_ptr) {
        if (val_ptr) {
            // we create a control box for the first time
            cb_ptr = new ControlBox<T>(val_ptr);
        }
    }

    SharedPointer(const SharedPointer &other) {
        on_acquire(other);
    }

    SharedPointer(SharedPointer &&other) noexcept {
        val_ptr = other.val_ptr;
        cb_ptr = other.cb_ptr;
        other.val_ptr = nullptr;
        other.cb_ptr = nullptr;
    }

    ~SharedPointer() { on_release(); }

    /**
     * Copies to take additional ownership of the variable stored within another SharedPointer.
     *
     * @param other The SharedPointer for us to take ownership of.
     * @return This with updated pointers.
     */
    SharedPointer &operator=(const SharedPointer &other) {
        if (this != &other) {
            on_release();
            on_acquire(other);
        }
        return *this;
    }

    /**
     * Steals to take additional ownership of the variable stored within another SharedPointer.
     * The other pointer will be left invalidated
     *
     * @param other The SharedPointer for us to steal ownership from.
     * @return This with updated pointers.
     */
    SharedPointer &operator=(SharedPointer &&other) noexcept {
        if (this != &other) {
            on_release();
            val_ptr = other.val_ptr;
            cb_ptr = other.cb_ptr;
            other.val_ptr = nullptr;
            other.cb_ptr = nullptr;
        }
        return *this;
    }

    T &operator*() const { return *val_ptr; }
    T *operator->() const { return val_ptr; }
    [[nodiscard]] size_t in_use() const { return cb_ptr ? cb_ptr->n_strong : 0; }

private:
    /**
    * Conducts a copy of the control and value pointers from another pointer
    * and increments the strong counter.
    *
    * @param other The other shared pointer we are acquiring from.
    */
    void on_acquire(const SharedPointer &other) {
        val_ptr = other.val_ptr;
        cb_ptr = other.cb_ptr;
        if (cb_ptr) {
            cb_ptr->n_strong++;
        }
    }

    /**
    * Reduces strong counter, frees memory if strong count is zero,
    * frees control box if all references (weak & strong) goes to 0.
    */
    void on_release() {
        if (cb_ptr) {
            cb_ptr->n_strong--;

            if (cb_ptr->n_strong == 0) {
                delete val_ptr;
                val_ptr = nullptr;
                if (cb_ptr->n_weak == 0) {
                    delete cb_ptr;
                    cb_ptr = nullptr;
                }
            }
        }
        val_ptr = nullptr;
        cb_ptr = nullptr;
    }
};

template<typename T, typename... Args>
SharedPointer<T> make_shared(Args &&... args) {
    auto *cb = new ControlBox<T>(std::forward<Args>(args)...);

    SharedPointer<T> ptr;
    ptr.val_ptr = cb->v_ptr;
    ptr.cb_ptr = cb;

    return ptr;
}

#endif //SHARED_POINTER_H
