package me.magnum.melonds.impl.layout

import me.magnum.melonds.domain.model.Rect
import me.magnum.melonds.domain.model.SCREEN_HEIGHT
import me.magnum.melonds.domain.model.SCREEN_WIDTH
import me.magnum.melonds.domain.model.WidescreenConfiguration
import kotlin.math.roundToInt

/**
 * Some 2D games can show more of their level at the sides of a DS screen. Works out which of the two screens have room
 * for that where they are shown. Kept free of Android classes so it can be unit tested.
 */
object Wide2DLayout {

    /** A display (or window) and the areas where it shows each DS screen */
    data class Place(
        val width: Int,
        val height: Int,
        val topScreens: List<Rect>,
        val bottomScreens: List<Rect>,
    )

    /** [width] is the one of the wide picture in native pixels, the same for both screens */
    data class Room(val width: Int, val top: Boolean, val bottom: Boolean) {
        val any get() = top || bottom
    }

    val NO_ROOM = Room(SCREEN_WIDTH, top = false, bottom = false)

    /**
     * @param viewWidth The width of the 3D view. When it is wide, the 2D has to be that wide too
     */
    fun findRoom(config: WidescreenConfiguration, viewWidth: Int, places: Collection<Place>): Room {
        if (!config.isEnabled) {
            return NO_ROOM
        }

        val widths = if (viewWidth > SCREEN_WIDTH) {
            listOf(viewWidth)
        } else {
            places.map { WidescreenLayoutCalculator.resolveViewWidth(config, it.width, it.height) }.distinct().sortedDescending()
        }
        return widths.filter { it > SCREEN_WIDTH }.map { width ->
            Room(
                width = width,
                top = places.any { place -> place.topScreens.any { wideRect(place, it, width, viewWidth > SCREEN_WIDTH) != null } },
                bottom = places.any { place -> place.bottomScreens.any { wideRect(place, it, width, false) != null } },
            )
        }.filter { it.any }.maxByOrNull { (if (it.top) 1 else 0) + (if (it.bottom) 1 else 0) } ?: NO_ROOM
    }

    /**
     * The area for a wide picture of the screen that [place] shows in [rect], or null if there it has to be the middle of
     * it. The middle always stays where the screen was, so touches still match.
     *
     * @param mayBeWide The layout may have made this area as wide as the picture already (the top screen, with wide 3D)
     */
    fun wideRect(place: Place, rect: Rect, width: Int, mayBeWide: Boolean): Rect? {
        if (rect.width <= 0 || rect.height <= 0) {
            return null
        }
        if (mayBeWide && rect.width.toFloat() / rect.height > (SCREEN_WIDTH + width) / 2f / SCREEN_HEIGHT) {
            return rect
        }

        val newWidth = (rect.width * width / SCREEN_WIDTH.toFloat()).roundToInt()
        val left = rect.x - (newWidth - rect.width) / 2
        // One or two pixels over the edge are only rounding
        if (left < -2 || left + newWidth > place.width + 2) {
            return null
        }
        val widened = Rect(left, rect.y, newWidth, rect.height)
        val coversAnother = (place.topScreens + place.bottomScreens).any { it != rect && it.overlaps(widened) }
        return widened.takeUnless { coversAnother }
    }

    private fun Rect.overlaps(other: Rect): Boolean {
        return x < other.x + other.width && other.x < x + width && y < other.y + other.height && other.y < y + height
    }
}
