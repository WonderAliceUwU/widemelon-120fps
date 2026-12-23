package me.magnum.melonds.impl.layout

import me.magnum.melonds.domain.model.BottomScreenMode
import me.magnum.melonds.domain.model.Rect
import me.magnum.melonds.domain.model.WidescreenConfiguration
import me.magnum.melonds.domain.model.WidescreenFallback
import me.magnum.melonds.domain.model.WidescreenMode
import me.magnum.melonds.impl.layout.Wide2DLayout.Place
import me.magnum.melonds.impl.layout.Wide2DLayout.Room
import org.junit.Assert.assertEquals
import org.junit.Assert.assertNull
import org.junit.Test

class Wide2DLayoutTest {

    private val config = WidescreenConfiguration(
        mode = WidescreenMode.AUTO,
        customWidth = 342,
        bottomScreenMode = BottomScreenMode.SWAP,
        overlaySizePercent = 40,
        overlayOpacityPercent = 85,
        fallback = WidescreenFallback.STRETCH,
    )
    private val full = Rect(0, 0, 1920, 1080)
    private val native = Rect(240, 0, 1440, 1080)
    private val wideTop = Place(1920, 1080, listOf(full), emptyList())

    private fun room(viewWidth: Int, vararg places: Place) = Wide2DLayout.findRoom(config, viewWidth, places.toList())

    @Test
    fun wideTopAndSecondDisplayWithoutRoom() {
        val second = Place(1280, 960, emptyList(), listOf(Rect(0, 0, 1280, 960)))
        assertEquals(Room(342, top = true, bottom = false), room(342, wideTop, second))
    }

    @Test
    fun wideTopAndSecondDisplayWithRoom() {
        assertEquals(Room(342, top = true, bottom = true), room(342, wideTop, Place(1920, 1080, emptyList(), listOf(native))))
    }

    @Test
    fun onlyTheBottomHasRoom() {
        val top = Place(1280, 960, listOf(Rect(0, 0, 1280, 960)), emptyList())
        assertEquals(Room(342, top = false, bottom = true), room(256, top, Place(1920, 1080, emptyList(), listOf(native))))
        // The top screen is hidden, as when toggling the bottom one
        assertEquals(Room(342, top = false, bottom = true), room(342, Place(1920, 1080, emptyList(), listOf(native))))
    }

    @Test
    fun noRoomInPortraitOrWithWidescreenOff() {
        val portrait = Place(1080, 1920, listOf(Rect(0, 0, 1080, 810)), listOf(Rect(0, 810, 1080, 810)))
        assertEquals(Wide2DLayout.NO_ROOM, room(256, portrait))
        assertEquals(Wide2DLayout.NO_ROOM, Wide2DLayout.findRoom(config.copy(mode = WidescreenMode.OFF), 256, listOf(wideTop)))
        assertEquals(Wide2DLayout.NO_ROOM, room(342))
    }

    @Test
    fun screenShownTwiceIsWideIfOnePlaceHasRoom() {
        val second = Place(1280, 960, listOf(Rect(0, 0, 1280, 960)), emptyList())
        assertEquals(Room(342, top = true, bottom = false), room(342, wideTop, second))
        assertNull(Wide2DLayout.wideRect(second, second.topScreens[0], 342, mayBeWide = true))
        assertEquals(full, Wide2DLayout.wideRect(wideTop, full, 342, mayBeWide = true))
    }

    @Test
    fun widenedAreaKeepsTheMiddleInPlace() {
        val place = Place(1920, 1080, emptyList(), listOf(native))
        assertEquals(Rect(-2, 0, 1924, 1080), Wide2DLayout.wideRect(place, native, 342, mayBeWide = false))
    }

    @Test
    fun widenedAreaNeverCoversAnotherScreen() {
        val bottom = Rect(200, 0, 640, 480)
        assertNull(Wide2DLayout.wideRect(Place(1920, 1080, listOf(Rect(900, 0, 800, 600)), listOf(bottom)), bottom, 342, false))
        // Small window over a wide top screen: it stays as it was
        val overlay = Rect(1312, 616, 576, 432)
        val place = Place(1920, 1080, listOf(full), listOf(overlay))
        assertEquals(Room(342, top = true, bottom = false), room(342, place))
    }
}
