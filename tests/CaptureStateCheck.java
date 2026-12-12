package dev.samsara.menu;
public final class CaptureStateCheck {
    private static void check(boolean condition, String name) {
        if (!condition) throw new AssertionError(name);
        System.out.println("PASS " + name);
    }
    public static void main(String[] args) {
        CaptureState state = new CaptureState();
        Object first = new Object(), second = new Object();
        check(!state.shouldApply(null, true), "missing surface waits");
        check(!state.shouldApply(first, false), "default off does not call a hidden API");
        check(state.shouldApply(first, true), "enable is pending");
        check(state.shouldApply(first, true), "failed attempt remains pending");
        state.applied(first, true);
        check(!state.shouldApply(first, true), "successful apply is not repeated");
        check(state.shouldApply(second, true), "new layer is applied despite unchanged setting");
        check(state.shouldApply(first, false), "disable clears a previously marked layer");
        state.invalidate();
        check(state.shouldApply(first, false), "surface callback cannot lose a pending clear");
        state.applied(first, false);
        check(!state.shouldApply(first, false), "clear success is cached");
        check(!state.shouldApply(second, false), "clean new layer stays off");
        state.applied(first, true);
        state.invalidate();
        check(state.shouldApply(second, true), "enabled state reapplied after recreation");
        state.applied(second, true);
        check(state.appliedLayer() == second, "teardown sees the layer that must be restored");
        state.applied(second, false);
        state.invalidate();
        check(state.appliedLayer() == null && !state.shouldApply(first, false), "restored teardown leaves no capture flag state");
    }
}
