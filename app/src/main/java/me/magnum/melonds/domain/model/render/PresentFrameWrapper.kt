package me.magnum.melonds.domain.model.render

data class PresentFrameWrapper(
    var isValidFrame: Boolean = false,
    var textureId: Int = 0,
    /** Width of the top screen in native pixels, 256 unless widescreen is active */
    var viewWidth: Int = 256,
    /** The bottom screen is that wide too: a 2D game that shows more of its level on both */
    var wideBottom: Boolean = false,
)
