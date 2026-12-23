package me.magnum.melonds.ui.emulator.render

import me.magnum.melonds.MelonEmulator
import me.magnum.melonds.domain.model.SCREEN_WIDTH
import me.magnum.melonds.domain.model.WidescreenConfiguration
import me.magnum.melonds.impl.layout.Wide2DLayout

/**
 * Gathers where each renderer shows the DS screens and tells the core which ones have room for a wide 2D picture, every
 * time that changes: a rotation, another layout, a second display that comes or goes.
 */
object Wide2DRoom {
    private val places = mutableMapOf<Any, Wide2DLayout.Place>()
    private var configuration: WidescreenConfiguration? = null
    private var viewWidth = SCREEN_WIDTH
    private var applied = Wide2DLayout.NO_ROOM

    /** @param configuration null if the sides can't be shown now, whatever the layout */
    @Synchronized
    fun setConfiguration(configuration: WidescreenConfiguration?, viewWidth: Int) {
        this.configuration = configuration
        this.viewWidth = viewWidth
        update()
    }

    /** @param place null if [owner] no longer shows anything */
    @Synchronized
    fun setPlace(owner: Any, place: Wide2DLayout.Place?) {
        if (place == null) {
            places.remove(owner)
        } else {
            places[owner] = place
        }
        update()
    }

    private fun update() {
        val room = configuration?.let { Wide2DLayout.findRoom(it, viewWidth, places.values) } ?: Wide2DLayout.NO_ROOM
        if (room != applied) {
            applied = room
            MelonEmulator.setWide2DRoom(room.width, room.top, room.bottom)
        }
    }
}
