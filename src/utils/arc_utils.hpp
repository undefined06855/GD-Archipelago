#pragma once
#include <arc/sync/mpsc.hpp>

namespace ap {

/**
 * The result from co_awaiting recv() can be unsafely unwrapped since there's no way the channel can run out of space
 * since the event only fires once
 */
template <class T>
class AsyncOnceEvent {
    arc::mpsc::MpscChannel<T> m_channel;
    geode::ListenerHandle m_holder;

public:
    AsyncOnceEvent(auto event) : m_channel(arc::mpsc::channel<T>()) {
        m_holder = event.listen([this, &event](T data) {
            m_holder.destroy();
            (void)m_channel.trySend(std::move(data));
        });
    }

    arc::mpsc::RecvAwaiter<T> recv() {
        return m_channel.recv();
    }
};

}
