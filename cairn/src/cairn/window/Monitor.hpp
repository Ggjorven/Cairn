#pragma once

#include <string>
#include <vector>
#include <cstdint>

#include "cairn/core/Exception.hpp"

namespace cairn
{

    // NOTE: Opaque type to be a pointer to an internal monitor handle
    class Monitor;

    ////////////////////////////////////////////////////////////////////////////////////
    // Exceptions
    ////////////////////////////////////////////////////////////////////////////////////
    CAIRN_EXCEPTION(MonitorPlatformInitException);

    ////////////////////////////////////////////////////////////////////////////////////
    // MonitorSpecification
    ////////////////////////////////////////////////////////////////////////////////////
    struct MonitorSpecification
    {
    public:
        std::string Name;

        struct
        {
            uint32_t Width;  // NOTE: Width in millimeters
            uint32_t Height; // NOTE: Height in millimeters
        } PhysicalSize;

        struct
        {
            uint32_t X;
            uint32_t Y;
        } Position; // Note: Position is specified in screen coordinates

        struct
        {
            uint32_t X;
            uint32_t Y;
            uint32_t Width;
            uint32_t Height;
        } WorkArea; // NOTE: Area not occupied by task bars or menus. Area is specified in screen coordinates.

    public:
        /*
         * @brief Retrieves primary monitor.
         *
         * @throws MonitorPlatformInitException if unable to initialize windowing platform.
         */
        [[nodiscard]] static MonitorSpecification get_primary_monitor();

        /*
         * @brief Retrieves all monitors.
         *
         * Retrieves all monitors. The primary monitor is the monitor at index 0.
         *
         * @throws MonitorPlatformInitException if unable to initialize windowing platform.
         */
        [[nodiscard]] static std::vector<MonitorSpecification> get_all_monitors();

        /*
         * @brief Returns internal monitor handle for example to use with Window.
         */
        [[nodiscard]] Monitor* get_handle() const noexcept
        {
            return m_Handle;
        }

    private:
        explicit MonitorSpecification(const std::string& name, uint32_t physicalWidth, uint32_t physicalHeight, uint32_t virtualX,
            uint32_t virtualY, uint32_t workAreaX, uint32_t workAreaY, uint32_t workAreaWidth, uint32_t workAreaHeight,
            Monitor* handle) noexcept;

    private:
        Monitor* m_Handle;
    };

}
