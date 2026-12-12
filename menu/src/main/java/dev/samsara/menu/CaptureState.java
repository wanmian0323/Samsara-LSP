package dev.samsara.menu;

/** State follows layer identity, not just the switch value. Failed applies are never cached. */
final class CaptureState {
    private Object layer;
    private boolean enabled, mayNeedClear;
    boolean shouldApply(Object currentLayer, boolean requested) {
        if (currentLayer == null) return false;
        return requested ? currentLayer != layer || !enabled : (currentLayer == layer && enabled) || (currentLayer != layer && mayNeedClear);
    }
    void applied(Object currentLayer, boolean value) {
        layer = currentLayer; enabled = value; mayNeedClear = value;
    }
    Object appliedLayer() { return enabled ? layer : null; }
    void invalidate() { layer = null; enabled = false; }
}

