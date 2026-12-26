module;

#include <chrono>
#include <concepts>

export module TimerModule;

template<typename T>
concept DurationType = requires(T a) {
    typename T::rep;
    typename T::period;
    { a.count() } -> std::same_as<typename T::rep>;
};

std::chrono::time_point<std::chrono::steady_clock> GetSystemTimepoint()
{
    return std::chrono::steady_clock::now();
}


export class TimerClass
{
public:
    using Nanoseconds = std::chrono::nanoseconds;
    using Microseconds = std::chrono::microseconds;
    using Milliseconds = std::chrono::milliseconds;

public:
    TimerClass() : base_tp_(GetSystemTimepoint())
    {
        prev_frame_tp_ = curr_frame_tp_ = base_tp_;
    }
    TimerClass(const TimerClass&) = delete;
    TimerClass& operator=(const TimerClass&) = delete;
    ~TimerClass() = default;

    void Frame()
    {
        prev_frame_tp_ = curr_frame_tp_;
        curr_frame_tp_ = GetSystemTimepoint();
    }

	template <DurationType Unit = Milliseconds>
    Unit GetTime() const
    {
        Unit curr_ms = std::chrono::duration_cast<Unit>(curr_frame_tp_.time_since_epoch());
        Unit base_ms = std::chrono::duration_cast<Unit>(base_tp_.time_since_epoch());

        return Unit{ curr_ms.count() - base_ms.count() };
    }

    template <DurationType Unit = Milliseconds>
    Unit GetElapsedTime() const
    {
        Unit curr_ms = std::chrono::duration_cast<Unit>(curr_frame_tp_.time_since_epoch());
        Unit prev_ms = std::chrono::duration_cast<Unit>(prev_frame_tp_.time_since_epoch());

        return Unit{ curr_ms.count() - prev_ms.count() };
	}

private:
    const std::chrono::time_point<std::chrono::steady_clock> base_tp_;
    std::chrono::time_point<std::chrono::steady_clock> prev_frame_tp_;
    std::chrono::time_point<std::chrono::steady_clock> curr_frame_tp_;
};
