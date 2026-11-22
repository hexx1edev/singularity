#ifndef SINGULARITY_EVENTBUS_HPP
#define SINGULARITY_EVENTBUS_HPP

#include <vector>
#include <unordered_map>
#include <memory>
#include <algorithm>
#include <rtti/typeid.hpp>

namespace singularity {

/**
 * @brief An event bus, that manages event subscriptions and publications.
 *
 * Very similar to Google Guava's EventBus.
 * It allows for decoupled communication between different parts of a system,
 * where the event publisher is not aware of the subscribers.
 */
class EventBus {
public:
    /**
     * @brief Subscribe a function to events of type Event.
     * @param func The function to call when an event of type Event is posted.
     * @tparam Event The type of event to subscribe to.
     */
    template <typename Event>
    void subscribe(void (*func)(const Event&)) {
        pool<Event>().push_back(std::make_unique<FuncListener<Event>>(func));
    }

    /**
     * @brief Subscribe a method to events of type Event.
     * @param obj The object to call the method on when an event of type Event is posted.
     * @param method The method to call when an event of type Event is posted.
     * @tparam Event The type of event to subscribe to.
     * @tparam Obj The type of the object.
     */
    template <typename Event, typename Obj>
    void subscribe(Obj* obj, void (Obj::*method)(const Event&)) {
        pool<Event>().push_back(std::make_unique<MethodListener<Event, Obj>>(obj, method));
    }

    /**
     * @brief Unsubscribe a function from events of type Event.
     * @param func The function to unsubscribe.
     * @tparam Event The type of event to unsubscribe from.
     */
    template <typename Event>
    void unsubscribe(void (*func)(const Event&)) {
        FuncListener<Event> target(func);
        removeIf<Event>(target);
    }

    /**
     * @brief Unsubscribe a method from events of type Event.
     * @param obj The object to unsubscribe the method from.
     * @param method The method to unsubscribe.
     * @tparam Event The type of event to unsubscribe from.
     * @tparam Obj The type of the object.
     */
    template <typename Event, typename Obj>
    void unsubscribe(Obj* obj, void (Obj::*method)(const Event&)) {
        MethodListener<Event, Obj> target(obj, method);
        removeIf<Event>(target);
    }

    /**
     * @brief Post an event to all subscribers of that event type.
     * @param e The event to post.
     * @tparam Event The type of the event being posted.
     */
    template <typename Event>
    void post(const Event& e) const {
        auto it = pools_.find(get_type_id<Event>());
        if (it == pools_.end()) return;

        auto& pool = *std::static_pointer_cast<Pool<Event>>(it->second);

        std::vector<ListenerBase<Event>*> snapshot;
        snapshot.reserve(pool.size());
        for (auto& l : pool) snapshot.push_back(l.get());

        for (auto* l : snapshot) l->invoke(e);
    }

    /**
     * @brief Unsubscribe all listeners of type Event.
     * @tparam Event The type of event to unsubscribe from.
     */
    template <typename Event>
    void unsubscribeAll() {
        pools_.erase(get_type_id<Event>());
    }

    /**
     * @brief Clears all subscriptions from the event bus.
     */
    void clear() {
        pools_.clear();
    }

private:
    template <typename Event>
    struct ListenerBase {
        virtual ~ListenerBase() = default;
        virtual void invoke(const Event&) const = 0;
        virtual bool equals(const ListenerBase&) const = 0;
    };

    template <typename Event>
    struct FuncListener : ListenerBase<Event> {
        using Func = void (*)(const Event&);

        Func func;
        
        explicit FuncListener(Func f) : func(f) {}

        void invoke(const Event& e) const override {
            func(e);
        }

        bool equals(const ListenerBase<Event>& other) const override {
            // We won't check for typeId since one function address can handle only one type of event
            return static_cast<const FuncListener&>(other).func == func;
        }
    };

    template <typename Event, typename Obj>
    struct MethodListener : ListenerBase<Event> {
        using Method = void (Obj::*)(const Event&);

        Obj* instance;
        Method method;

        MethodListener(Obj* i, Method m) : instance(i), method(m) {}

        void invoke(const Event& e) const override {
            (instance->*method)(e);
        }

        bool equals(const ListenerBase<Event>& other) const override {
            auto& obj = static_cast<const MethodListener&>(other);
            return obj.instance == instance && obj.method == method;
        }
    };

    template <typename Event>
    using Pool = std::vector<std::unique_ptr<ListenerBase<Event>>>;

    template <typename Event>
    Pool<Event>& pool() {
        auto id = get_type_id<Event>();

        auto it = pools_.find(id);
        if (it == pools_.end())
            it = pools_.emplace(id, std::make_shared<Pool<Event>>()).first;
        
        return *std::static_pointer_cast<Pool<Event>>(it->second);
    }

    template <typename Event>
    void removeIf(const ListenerBase<Event>& target) {
        auto& p = pool<Event>();
        for (size_t i = 0; i < p.size(); ) {
            if (p[i]->equals(target)) {
                std::swap(p[i], p.back());
                p.pop_back();
            } else {
                ++i;
            }
        }
    }

    std::unordered_map<TypeId, std::shared_ptr<void>> pools_;
};

}

#endif // SINGULARITY_EVENTBUS_HPP