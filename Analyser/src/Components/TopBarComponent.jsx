import React from "react";

import { HomeIcon, CpuChipIcon, RocketLaunchIcon, DocumentTextIcon, MapIcon, SparklesIcon } from "@heroicons/react/24/outline";

function TopBarEntry({ text, link, selected }) {
    if (text == selected) {
        return (
            <a href = {link}>
                <div class = "bg-slate-200 px-8 rounded-md cursor-pointer flex items-center w-fit h-full">
                    <p class = "text-slate-700 font-bold text-md select-none">{text}</p>
                </div>
            </a>
        );
    } else {
        return (
            <a href = {link}>
                <div class = "group hover:bg-slate-100 px-8 rounded-md cursor-pointer flex items-center w-fit h-full">
                    <p class = "text-slate-700 font-bold text-md select-none">{text}</p>
                </div>
            </a>
        );
    }
}

export default function TopBarComponent({ selected }) {
    return (
        <div class = "bg-white w-full flex-none flex gap-4 pl-4 flex-row h-20 py-4 border-b-1 border-slate-300">
            <TopBarEntry text = "Cumulative Memory" link = "#memory_screen/cumulative_memory_screen" selected = {selected} />
            <TopBarEntry text = "Individual Operations" link = "#memory_screen/individual_operations_screen" selected = {selected} />
        </div>
    )
}