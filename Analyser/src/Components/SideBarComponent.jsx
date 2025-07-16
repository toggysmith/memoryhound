import React from "react";

import { HomeIcon, CpuChipIcon, DocumentTextIcon, MapIcon } from "@heroicons/react/24/outline";

function SideBarEntry({ icon, text, link }) {
    return (
        <a href = {link}>
            <div class = "group hover:bg-indigo-700 mx-4 mt-4 p-2 rounded-md cursor-pointer flex items-center gap-3">
                {icon}
                <p class = "text-slate-200 group-hover:text-white font-bold text-md select-none">{text}</p>
            </div>
        </a>
    );
}

export default function SideBarComponent() {
    return (
        <div class = "bg-indigo-600 w-[250px] flex-none">
            <SideBarEntry icon = {<HomeIcon class = "size-7 text-slate-200 group-hover:text-white" />} text = "Summary" link = "#summary_screen" />
            <SideBarEntry icon = {<CpuChipIcon class = "size-7 text-slate-200 group-hover:text-white" />} text = "Memory" link = "#memory_screen/cumulative_memory_screen" />
            <SideBarEntry icon = {<DocumentTextIcon class = "size-7 text-slate-200 group-hover:text-white" />} text = "Sources" link = "#sources_screen" />
            <SideBarEntry icon = {<MapIcon class = "size-7 text-slate-200 group-hover:text-white" />} text = "Tracing" link = "#tracing_screen" />
        </div>
    )
}