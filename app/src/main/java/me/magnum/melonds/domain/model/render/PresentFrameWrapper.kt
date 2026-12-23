package me.magnum.melonds.domain.model.render

data class PresentFrameWrapper(
    var isValidFrame: Boolean = false,
    var textureId: Int = 0,
    /** Width of the picture in native pixels, 256 unless widescreen is active */
    var viewWidth: Int = 256,
    /** Which screens show more of a 2D level at the sides ([WIDE_2D_TOP], [WIDE_2D_BOTTOM]), and [WIDE_2D_ONLY] */
    var wide2D: Int = 0,
) {
    companion object {
        const val WIDE_2D_TOP = 1
        const val WIDE_2D_BOTTOM = 2
        /** The picture is wide only because of the 2D: a screen without it has nothing at the sides */
        const val WIDE_2D_ONLY = 4
    }
}
